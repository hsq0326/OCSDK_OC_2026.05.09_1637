/**********************************************
* @Author: jianshu.liao
* @Date:   2025-08-13 11:01:22
* @Describe:
*
* @Last modified by:   hanrong.wu
* @Last modified time: 2025-08-15 10:41:09
* @Change log:
*
******************************************/
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_file.h"
#include "um_sys.h"

#if 1 //USB printf
#define MAX_URC_LEN       128
char urc_ary[MAX_URC_LEN]={0};
#define UM_FILE_DEBUG(fmt, args...) do { memset(urc_ary,0,MAX_URC_LEN); snprintf(urc_ary, MAX_URC_LEN, "[um_file] "fmt, ##args); um_usb_printf(urc_ary);} while(0)
#else
// LOG printf
#define UM_FILE_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_file] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)
#endif

#define TEST_FILE_NAME               "name_test_file"
#define TEST_DIR_FILE_NAME           "dir/name_test_file"
#define TEST_FILE_RENAME             "rename_test_file"
#define LIST_PREFIX_STR              "find file: "
#define STR_TEST_DATA                "1234567890QWERTYUIOP你好"
#define STR_TEST_DATA_LEN            sizeof(STR_TEST_DATA)
#define PRE_MAX_LENGTH       (256)


// 测试读写开关文件
static void case_test_rw_open_close(void)
{
    UM_FILE_DEBUG(" START FILE READ WRITE OPEN CLOSE !");
    int offset = 0;
    char *read_buffer = NULL;
    int fd = um_fs_open(TEST_FILE_NAME, UM_FS_WBPLUS);
    if(fd < 0)
    {
        UM_FILE_DEBUG("open filename:%s fail", TEST_FILE_NAME);
        goto error;
    }

    int write_result = um_fs_write(fd, STR_TEST_DATA, STR_TEST_DATA_LEN);
    if(write_result < 0)
    {
        UM_FILE_DEBUG("write data fail filename:%s ", TEST_FILE_NAME);
        goto error;
    }
    UM_FILE_DEBUG("write data success len:%d", write_result);
    int result = um_fs_seek(fd, offset , UM_FS_SEEK_SET);
    if(result < 0)
    {
        UM_FILE_DEBUG("write data fail filename:%s ", TEST_FILE_NAME);
        goto error;
    }
    read_buffer = (char*)malloc(write_result + 1);
    if(read_buffer == NULL)
    {
        UM_FILE_DEBUG(" malloc fail");
        goto error;
    }
    memset(read_buffer, 0, write_result + 1);

    UM_FILE_DEBUG("start read file data");
    result = um_fs_read(fd, read_buffer, write_result);
    if(result < 0)
    {
        UM_FILE_DEBUG(" read data fail filename:%s", TEST_FILE_NAME);
        goto error;
    }
    UM_FILE_DEBUG(" read_buffer:%s", read_buffer);

    result = um_fs_close(fd);
    if(result < 0)
    {
        UM_FILE_DEBUG(" close fail filename:%s", TEST_FILE_NAME);
        goto error;
    }
error:

    if(read_buffer)
        free(read_buffer);

    UM_FILE_DEBUG(" END FILE READ WRITE OPEN CLOSE !");
    return ;
}


static void case_test_get_filesys_info(void)
{
    UM_FILE_DEBUG(" START GET FILESYS INFO !");
    int result = um_fs_exist(TEST_FILE_NAME);
    if(result != 1 )
    {
        UM_FILE_DEBUG("file no exist");
        return;
    }
    UM_FILE_DEBUG("find file:%s", TEST_FILE_NAME);
    result = um_fs_filesize(TEST_FILE_NAME);
    if(result < 0)
    {
        UM_FILE_DEBUG("get file size fail");
        return;
    }
    UM_FILE_DEBUG("success get filename:%s,size:%d", TEST_FILE_NAME , result);
    int filesys_total_size = um_fs_get_system_size();
    uint64_t free_total_size;
    um_fs_spaceinfo(&free_total_size);
    UM_FILE_DEBUG("filesys_total_size:%d,%llu", filesys_total_size, free_total_size);
    UM_FILE_DEBUG(" END GET FILESYS INFO !");
}

static void demo_list_print_cb(const um_fileinfo_t *event)
{
    if(event->is_directory == true)
        UM_FILE_DEBUG("%s\"%s\"", LIST_PREFIX_STR, event->base_path);
    else
        UM_FILE_DEBUG("%s\"%s\",%ld", LIST_PREFIX_STR, event->base_path, (long)event->file_size);

}

static void case_test_rename_del_file(void)
{
    UM_FILE_DEBUG(" START RENAME DEL FILE !");
    um_fs_traverse_dir("", demo_list_print_cb, NULL);
    int result = um_fs_rename(TEST_FILE_NAME, TEST_FILE_RENAME);
    if(result < 0){
        UM_FILE_DEBUG("rename is fail");
        return ;
    }
    UM_FILE_DEBUG("rename is ok");
    um_fs_traverse_dir("", demo_list_print_cb, NULL);
    result = um_fs_delete(TEST_FILE_RENAME);
    if(result < 0){
        UM_FILE_DEBUG("delete file fail");
        return;
    }
    UM_FILE_DEBUG("delete ok");

    UM_FILE_DEBUG(" END RENAME DEL FILE !");
}


static void case_test_truncate_file(void)
{
    UM_FILE_DEBUG(" START TRUNCATE FILE !");
    int truncate_len = 15;
    int offset = 0;
    int fd = um_fs_open(TEST_FILE_NAME,UM_FS_RB);
    char *read_buffer = NULL;
    read_buffer = (char*)malloc(truncate_len + 1);
    if(!read_buffer)
        UM_FILE_DEBUG("read buffer malloc fail");
    memset(read_buffer,0, truncate_len + 1);
    if(fd > 0)
    {
        um_fs_truncate(TEST_FILE_NAME, truncate_len, fd, UM_FS_RB);
        um_fs_seek(fd, offset, UM_FS_SEEK_SET);
        int read_result = um_fs_read(fd, read_buffer, truncate_len);
        UM_FILE_DEBUG("read truncate_file len:%d,data:%s", read_result, read_buffer);
        int close_result = um_fs_close(fd);
        if(close_result < 0)
            UM_FILE_DEBUG("close fail!");
        um_fs_traverse_dir("", demo_list_print_cb, NULL);
    }

    if(read_buffer)
        free(read_buffer);

    UM_FILE_DEBUG(" END TRUNCATE FILE !");
}

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
#define TEST_EXT_FILE_NAME               "D:/name_test_file"
static void case_test_ext_rw_open_close(void)
{
    UM_FILE_DEBUG(" START EXT FILE READ WRITE OPEN CLOSE !");
    int offset = 0;
    char *read_buffer = NULL;
    int fd = um_fs_open(TEST_EXT_FILE_NAME, UM_FS_WBPLUS);
    if(fd < 0)
    {
        UM_FILE_DEBUG("open filename:%s fail", TEST_EXT_FILE_NAME);
        goto error;
    }

    int write_result = um_fs_write(fd, STR_TEST_DATA, STR_TEST_DATA_LEN);
    if(write_result < 0)
    {
        UM_FILE_DEBUG("write data fail filename:%s ", TEST_EXT_FILE_NAME);
        goto error;
    }
    UM_FILE_DEBUG("write data success len:%d", write_result);
    int result = um_fs_seek(fd, offset , UM_FS_SEEK_SET);
    if(result < 0)
    {
        UM_FILE_DEBUG("write data fail filename:%s ", TEST_EXT_FILE_NAME);
        goto error;
    }
    read_buffer = (char*)malloc(write_result + 1);
    if(read_buffer == NULL)
    {
        UM_FILE_DEBUG(" malloc fail");
        goto error;
    }
    memset(read_buffer, 0, write_result + 1);

    UM_FILE_DEBUG("start read file data");
    result = um_fs_read(fd, read_buffer, write_result);
    if(result < 0)
    {
        UM_FILE_DEBUG(" read data fail filename:%s", TEST_EXT_FILE_NAME);
        goto error;
    }
    UM_FILE_DEBUG(" read_buffer:%s", read_buffer);

    result = um_fs_close(fd);
    if(result < 0)
    {
        UM_FILE_DEBUG(" close fail filename:%s", TEST_EXT_FILE_NAME);
        goto error;
    }
error:

    if(read_buffer)
        free(read_buffer);

    UM_FILE_DEBUG(" END EXT FILE READ WRITE OPEN CLOSE !");
    return ;
}
#endif

void um_file_demo_main(void)
{
    UM_FILE_DEBUG("!TEST FILE START!");
    case_test_rw_open_close();
    case_test_get_filesys_info();
    case_test_truncate_file();
    case_test_rename_del_file();
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
    case_test_ext_rw_open_close();
#endif
    UM_FILE_DEBUG("!FINSH FILE TEST!");
}











