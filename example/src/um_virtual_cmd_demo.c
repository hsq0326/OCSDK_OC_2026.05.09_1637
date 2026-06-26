#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_virtual_cmd.h"
#include "um_virtual_cmd_demo.h"

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

#define UM_VIRTUAL_CMD_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_virtual_cmd] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

void um_vat_callback(uint8_t* res_data, uint32_t res_len)
{
    UM_VIRTUAL_CMD_DEBUG("um_vat_callback [%d|%s]", res_len, res_data);
}

void um_virtual_cmd_demo(void)
{
    int32_t ret = 0;
    osDelay(5000);
    uint8_t buf[128] = {0x0};
    uint32_t buf_len = sizeof(buf);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_cmd_demo begin");

    ret = um_virtual_at_cmd((uint8_t *)"AT+CGMR\r", strlen("AT+CGMR\r"), 1000, NULL, 1, NULL, buf, &buf_len);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_cmd ret %d", ret);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_cmd %d, %s", buf_len, buf);
    memset(buf, 0x0, sizeof(buf));
    buf_len = sizeof(buf);
    ret = um_virtual_at_cmd((uint8_t *)"ATI\r", strlen("ATI\r"), 1000, NULL, 1, NULL, buf, &buf_len);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_cmd ret %d", ret);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_cmd %d, %s ", buf_len, buf);

    ret = um_virtual_at_open(um_vat_callback);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_open ret %d", ret);
    ret = um_virtual_at_send((uint8_t *)"AT+CEREG?\r", strlen("AT+CEREG?\r"));
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_send ret %d", ret);
    ret = um_virtual_at_close();
    UM_VIRTUAL_CMD_DEBUG("um_virtual_at_close ret %d", ret);
    UM_VIRTUAL_CMD_DEBUG("um_virtual_cmd_demo end");
    return;
}



