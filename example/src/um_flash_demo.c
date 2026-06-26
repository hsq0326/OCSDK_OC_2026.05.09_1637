#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "um_flash.h"
#include "errcode.h"
#include "um_oc_fs_size.h"

extern void mg_log(const char *fmt, ...);
void sdk_demo_devflash(void)
{
#ifdef SUPPORT_APP_PROGRAM_A
#ifdef CFG_JHL_OC_ENABLE
    errcode_t ret = ERRCODE_FAIL;
    unsigned int addr = JHL_PROGRAM_FLASH_START - FLASH_START;
    uint8_t read_buf[32] = {0x0};
    uint8_t write_buf[] = {"sdk_demo_devflash test"};
    ret = flash_do_erase_4k(addr, 4096, 0);
    if(ret != ERRCODE_SUCC)
    {
        mg_log("flash_do_erase_4k fail");
        return;
    }
    mg_log("flash_do_erase_4k succ");
    ret = flash_do_write(addr, write_buf, sizeof(write_buf), 0);
    if(ret != ERRCODE_SUCC)
    {
        mg_log("flash_do_write fail");
        return;
    }
    mg_log("flash_do_write succ");
    ret = flash_do_read(addr, read_buf, sizeof(read_buf), 0);
    if(ret != ERRCODE_SUCC)
    {
        mg_log("flash_do_write fail");
        return;
    }
    mg_log("flash_do_write succ,the buf is %s",read_buf);
#endif
#endif
}

