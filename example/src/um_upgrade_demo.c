#include <stdio.h>
#include "um_upgrade.h"
#include "um_sys.h"
#include "um_os.h"
#include "um_errno.h"

#define UM_UPGRADE_ERASE_TIMEOUT_S      180
#define FW_LENGTH  1024

static osSemaphoreId_t s_um_upgrade_binary = NULL;
const static uint8_t fw_buf[FW_LENGTH] = {0};

static void um_upgrade_binary_create(void)
{
    if (s_um_upgrade_binary == NULL)
    {
        s_um_upgrade_binary = osSemaphoreNew(1, 0, NULL);
    }
}

static int32_t um_upgrade_give_binary(void)
{
    if (s_um_upgrade_binary) {
        if (osSemaphoreRelease(s_um_upgrade_binary) != osOK) {
            return -1;
        }
    }
    return 0;
}

static int um_upgrade_take_binary(void)
{
    if (s_um_upgrade_binary) {
        if (osSemaphoreAcquire(s_um_upgrade_binary, (uint32_t)osMs2Tick((uint64_t)UM_UPGRADE_ERASE_TIMEOUT_S * 1000)) != osOK)
        {
            return -1;
        }
        return 0;
    }

    return -1;
}

static void um_upgrade_write_cb(uint8_t result)
{
    (void ) result;
    um_uart_printf("write upgrade file success");
    um_upgrade_give_binary();
}

static void um_upgrade_open_cb(uint8_t result)
{
    if(result == UM_ERR_OK)
    {
        um_uart_printf("open upgrade file success");
        um_upgrade_give_binary();
    }
}

void um_upgrade_demo(void)
{
    int32_t ret = 0;

    um_upgrade_binary_create();
    if(UM_ERR_OK != um_upgrade_file_open(um_upgrade_open_cb))
    {
        um_uart_printf("open upgrade file error");
        return;
    }
    um_upgrade_take_binary();

    ret = um_upgrade_file_write(fw_buf, FW_LENGTH, um_upgrade_write_cb);

    if (UM_ERR_OK != ret)
    {
        um_uart_printf("write upgrade file error %d", ret);
        return;
    }
    um_upgrade_take_binary();

    if(UM_ERR_OK != um_upgrade_start())
    {
        um_uart_printf("upgrade_start error");
    }
}
