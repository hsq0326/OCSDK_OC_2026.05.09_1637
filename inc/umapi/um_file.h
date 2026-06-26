#ifndef __UM_FILE_H__
#define __UM_FILE_H__

#include <stdint.h>
#include <stdbool.h>

#define UM_FS_RB   (0)          // O_RDONLY
#define UM_FS_WB   (1)          // O_WRONLY | O_TRUNC | O_CREAT         清空写
#define UM_FS_AB   (2)          // O_WRONLY | O_APPEND | O_CREAT        追加写
#define UM_FS_WBPLUS   (3)      // O_RDWR | O_TRUNC | O_CREAT
#define UM_FS_ABPLUS   (4)      // O_RDONLY | O_APPEND | O_CREAT
#define UM_FS_RBPLUS   (5)      // O_RDWR | O_APPEND
#define UM_FS_WBAPLUS  (6)      // O_RDWR | O_APPEND | O_CREAT
#define UM_FS_WRB      (7)      // O_RDWR | O_CREAT                     可读写，且可通过seek 偏移到具体位置写

#define UM_FS_SEEK_SET   (0)
#define UM_FS_SEEK_CUR   (1)
#define UM_FS_SEEK_END   (2)

#ifndef UM_FILE_NAME_SIZE
#define UM_FILE_NAME_SIZE   (128 + 1)
#endif


typedef struct {

    const char *base_path;   // 当前扫描的基路径
    const char *entry_name;  // 当前条目名称（文件或目录名）
    long file_size;         // 文件大小（仅文件有效）
    bool is_directory;      //文件类型
    void *user_data;         // 用户自定义数据
} um_fileinfo_t;
typedef struct {
    int file_count;         // 文件总数
    long long total_size;   // 文件总大小（字节）
} fs_stats_t;

typedef struct
{
   int8_t       file_name[UM_FILE_NAME_SIZE];
   int32_t      time;          /* updated time stamp when modified */
   int32_t      date;          /* updated date stamp when modified */
   uint32_t     size;          /* size of file data in bytes */
   uint16_t     permissions;   /* UM_S_DIR or UM_S_IRWXU | UM_S_IRWXG | UM_S_IRWXW */
} UM_DIRENT_INFO_S;

typedef void (*app_lfs_completed_callback)(int32_t result);

typedef void (*fs_event_callback_t)(const um_fileinfo_t *event);

/*
 * @brief   Create or open a file (file path can be passed in)
 *
 * @param   [in] file_name: The file name you want to open or create
 *          Note1:No need to pass in the mount point, simply enter the file path or
 *          file name,be careful not to exceed 2 layers in the file path
 *          Note2: Max open 13 files at the same time
 * @param   [in] flag:Open file format
 *
 * @return  fail return -1; suss:return file_fd
 */
int32_t um_fs_open(const char *file_name ,int32_t flag);
/*
 * @brief   Write Data Into A File
 *
 * @param   [in] fd: file descriptor
 * @param   [in] buf:write data
 * @param   [in] buf:write data length
 *
 * @return  fail return -1; suss:return write_length
 */
int32_t um_fs_write ( int32_t fd, const void * buf, uint32_t size );
/*
 * @brief   Read Content From A File
 *
 * @param   [in] fd: file descriptor
 * @param   [out] buf:read data
 * @param   [in] buf:read data length
 *
 * @return  fail return -1; suss:return read_length
 */
int32_t um_fs_read ( int32_t fd,  void* buf, uint32_t size );
/*
 * @brief   Close File
 *
 * @param   [in] fd: file descriptor

 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_close(int32_t fd);
/*
 * @brief   File Pointer Positioning
 *
 * @param   [in] fd: file descriptor
 * @param   [in] offset: file offset
 * @param   [in] whence: 0:CM_FS_SEEK_SET
 *                       1:CM_FS_SEEK_CUR
 *                       2:CM_FS_SEEK_END

 * @return  fail return -1; suss:return pos postition
 */
int32_t um_fs_seek(int32_t fd, int32_t offset, int32_t whence);
/*
 * @brief   Delete File
 *
 * @param   [in] file_name: delete filename
 *          Note: must close then delete

 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_delete(const char* file_name);
/*
 * @brief   Rename File
 *
 * @param   [in] src: old file name
 * @param   [in] dest: new file name
            Note: must close file first
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_rename(const char* src, const char* dest);
/*
 * @brief   Get File Size
 *
 * @param   [in] file_name: Want to get the file name of size
 *
 * @return  fail return -1; suss:return filesize
 */
int32_t um_fs_filesize  ( const char * file_name );
/*
 * @brief   Determine if the file exists
 *
 * @param   [in] file_name: Want to Determine the file name
 *
 * @return  -1: fial
             0: file not exist
             1: file exist
 */
int32_t um_fs_exist  (const char* file_name);

/*
 * @brief   Traverse the file list
 * NOTE:(If the file is in the file path, only the file path will be returned without the file name )
 *
 * @param   [in] base_path: file path
 *          [in] callback:  callback get file info
 *          [in] user_data: custom parameters
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_traverse_dir(const char *base_path, fs_event_callback_t callback, void* user_data);
/*
 * @brief   Traverse the file list,but only get file total count and total_size
 *
 * @param   [in] base_path: file path
 *          [in] file_count: filesystem all file count
 *          [in] total_size: all file total size
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_traverse_dir_only_stats(const char *base_path, int *file_count, long long *total_size);

/*
 * @brief   Traverse the file list
 *
 * @param   [in] base_path: file path
 *          [in] callback:  callback get file info
 *          [in] user_data: custom parameters
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_traverse_dir_with_filename(const char *base_path, fs_event_callback_t callback, void *user_data);

/*
 * @brief   Find the first entry that matches the path pattern.
 *
 * @param   [in] path: path pattern such as "D:/" or "dir/"
 *          [out] f_info: first matched entry info
 * @return  fail return -1; param error return -2; suss:return 0
 */
int32_t um_fs_find_first(const char *path, UM_DIRENT_INFO_S *f_info);

/*
 * @brief   Continue enumerating entries after um_fs_find_first.
 *
 * @param   [out] f_info: next matched entry info
 * @return  fail return -1; param error return -2; suss:return 0
 */
int32_t um_fs_find_next(UM_DIRENT_INFO_S *f_info);
/*
 * @brief   truncate the file list
 *
 * @param   [in] filename: file path
 *          [in] target_size: truncate length
 *          [in] src_fd : file handle
            [in] oldfile_size: first parameters(filename) file size
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_truncate(const char* filename, uint32_t target_size, int32_t src_fd, int mode);

/*
 * @brief   Rename File or Move File
 *
 * @param   [in] src: old file name
 * @param   [in] dest: new file name
            Note: must close file first
            Note2: If the front and back paths are different
            and the file name is the same, it is a moved file
 * @return  fail return -1; suss:return 0
 */
int32_t um_fs_move(const char *old_path, const char *new_path);

 

/*
 * @brief   get file system space size
 *
 * @param   [in] total: total size of system space
 * @return  fail return -1; suss:return free space
 */
uint64_t um_fs_spaceinfo( uint64_t* freesize);

uint64_t um_fs_get_system_size(void);

int32_t um_fs_open_asynch(const char *file_name, int32_t flag, app_lfs_completed_callback callback);
int32_t um_fs_write_asynch ( int32_t fd, const void * buf, uint32_t size, app_lfs_completed_callback callback);
/*
 * @brief   set file system forcefully interrupt network default true!!!
 *
 * @param   [in] net_disc: force interrupt network
 *              NOTE: When the input parameter fore_net_isc of the interface is true,
                    it will force the business to stop, prioritize the execution of flash tasks,
                    and complete the executionAfter completion, recovery can be carried out,
                    and large data operations can be performed at this time

                When the input parameter fore_net_isc of the interface is false,
                the LFS task will perform a space insertion operation based on
                the flash permission time window,At this time, it is not recommended
                to perform large-scale operations. It is recommended to frequently write
                 short byte data with a data volume of [512,20k] and less than 512 Joining causes flash lifespan loss
 */
void um_configure_set_net_disc(bool net_disc);
//int32_t check_file_is_opened(int fd);

int32_t um_fs_mkdir_sync(const char *dir);

#endif
