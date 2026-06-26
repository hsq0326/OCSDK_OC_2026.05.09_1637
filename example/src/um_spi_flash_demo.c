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
#include "um_sys.h"
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
#include "um_spi_flash.h"
#endif

#define UM_FLASH_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_flash] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
void um_spi_flash_demo(void)
{
    uint8_t manu_id = 0;
    uint8_t device_id = 0;
    int ret = 0;
    ret = um_get_external_spiflash_chipinfo(&manu_id, &device_id);
    UM_FLASH_DEBUG("uapi_spiflash_chipinfo %d", ret);
    UM_FLASH_DEBUG("manu_id 0x%x device_id 0x%x", manu_id, device_id);

    uint32_t addr_start = 0x100000;
    char test_buf[1024] = {0x0};

    memset(test_buf, 0x0, sizeof(test_buf));
    ret = um_external_spiflash_read(addr_start, (uint8_t *)test_buf, 1024);
    UM_FLASH_DEBUG("um_external_spiflash_read %d", ret);
    UM_FLASH_DEBUG("buf 0x%X 0x%X 0x%X 0x%X", test_buf[0], test_buf[256], test_buf[512], test_buf[1023]);

    ret = um_external_spiflash_erase(addr_start, 64*1024);
    UM_FLASH_DEBUG("uapi_spiflash_erase %d", ret);

    memset(test_buf, 0x5A, sizeof(test_buf));
    ret = um_external_spiflash_write(addr_start, (uint8_t *)test_buf, 1024);
    UM_FLASH_DEBUG("uapi_spiflash_write %d", ret);

    memset(test_buf, 0x0, sizeof(test_buf));
    ret = um_external_spiflash_read(addr_start, (uint8_t *)test_buf, 1024);
    UM_FLASH_DEBUG("uapi_spiflash_read %d", ret);
    UM_FLASH_DEBUG("buf 0x%X 0x%X 0x%X 0x%X", test_buf[0], test_buf[256], test_buf[512], test_buf[1023]);

}
#endif
