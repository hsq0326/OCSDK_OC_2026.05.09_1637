#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "time.h"
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_nv.h"

#define UM_NV_WRITE_TEST (0)

#define UM_NV_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_nv] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

#if UM_NV_WRITE_TEST == 1
typedef enum {
    TESE_NV_FLAG_READ = 1,
    TESE_NV_FLAG_DELETE = 2,
}test_nv_flag_type_e;

uint32_t test_get_nv_test_flag(void)
{
    uint16_t test_key = UM_NV_OC_CUSTOM_KEY_ID_0;
    uint16_t kvalue_length = 0;
    int32_t ret = 0;
    uint32_t flag = TESE_NV_FLAG_READ;
    uint32_t count = 0;
    ret = um_nv_read(test_key, sizeof(count), &kvalue_length, (uint8_t *)&count);
    if (ret != UM_ERR_OK) {
        flag = TESE_NV_FLAG_READ;
    }
    count++;
    if (0 == count % 10) {
        flag = TESE_NV_FLAG_DELETE;
    }
    if (count > 100000) {
        count = 0;
    }
    ret = um_nv_write(test_key, (uint8_t *)&count, sizeof(count));
    UM_NV_DEBUG("write nv %d ,count %u, ret %d", test_key,count, ret);

    return flag;
}
#endif

void test_delete_nv(uint16_t test_key)
{
    int32_t ret = um_nv_delete_key(test_key);
    if (ret != UM_ERR_OK) {
        UM_NV_DEBUG("delete nv err %d", ret);
    } else {
        UM_NV_DEBUG("delete nv success %d", ret);
    }
}

void test_nv_init_or_read(uint16_t test_key, uint16_t test_key_len)
{
    uint16_t kvalue_length = 0;
    uint8_t buf[UM_NV_OC_CUSTOM_LEN_MAX] = {0x0};
    int32_t ret = 0;
    int i = 0;
    UM_NV_DEBUG("test_nv_init_or_read begin, key %d, len %d", test_key, test_key_len);
    ret = um_nv_read(test_key, sizeof(buf),&kvalue_length, buf);
    if (UM_OC_ERR(UM_ERR_CODE_NV_KEY_NOT_FOUND) == ret) {
        UM_NV_DEBUG("nv %d is not exist, will write nv", test_key);
        for (i = 0; i < UM_NV_OC_CUSTOM_LEN_MAX; i++) {
            buf[i] = 0x30 + i % 10 + test_key;
        }
        ret = um_nv_write(test_key, buf, test_key_len);
        if (ret != UM_ERR_OK) {
            UM_NV_DEBUG("write nv err %d", ret);
        } else {
            UM_NV_DEBUG("write nv success %d", ret);
        }
        goto end;
    } else if (ret != UM_ERR_OK) {
        UM_NV_DEBUG("nv %d read error", test_key);
        return;
    }
    UM_NV_DEBUG("nv %d read success, len %d", test_key, kvalue_length);

    //check
    for (i = 0; i < kvalue_length; i++) {
        if (buf[i] != (0x30 + i % 10 + test_key)) {
            UM_NV_DEBUG("nv %d check fail", test_key, kvalue_length);
            goto end;
        }
    }
    UM_NV_DEBUG("nv %d check success", test_key);
end:
    UM_NV_DEBUG("test_nv_init_or_read end");
    return;
}

#if UM_NV_WRITE_TEST == 1
void test_nv_read_write_delete(void)
{
    uint32_t flag = test_get_nv_test_flag();
    if (TESE_NV_FLAG_READ == flag) {
        test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_1, UM_NV_OC_CUSTOM_LEN_MAX/8);
        test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_2, UM_NV_OC_CUSTOM_LEN_MAX/4);
        test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_3, UM_NV_OC_CUSTOM_LEN_MAX/2);
        test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_4, UM_NV_OC_CUSTOM_LEN_MAX);
    } else {
        test_delete_nv(UM_NV_OC_CUSTOM_KEY_ID_1);
        test_delete_nv(UM_NV_OC_CUSTOM_KEY_ID_2);
        test_delete_nv(UM_NV_OC_CUSTOM_KEY_ID_3);
        test_delete_nv(UM_NV_OC_CUSTOM_KEY_ID_4);
    }
    return;
}
#endif

void um_nv_demo(void)
{
    test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_1, UM_NV_OC_CUSTOM_LEN_MAX/8);
    test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_2, UM_NV_OC_CUSTOM_LEN_MAX/4);
    test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_3, UM_NV_OC_CUSTOM_LEN_MAX/2);
    test_nv_init_or_read(UM_NV_OC_CUSTOM_KEY_ID_4, UM_NV_OC_CUSTOM_LEN_MAX);
    return;
}

