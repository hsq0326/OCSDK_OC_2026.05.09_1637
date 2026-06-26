#include <stdio.h>
#include <string.h>
#include "um_gpio.h"
#include "um_oc_ext_spiflash_config.h"

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
int um_get_oc_external_flash_config(um_spi_flash_cfg_t *cfg)
{
    if (NULL == cfg) {
        return -1;
    }
    um_spi_flash_cfg_t flash_cfg = {0};
    flash_cfg.spi_id = UM_SPI_DEV_1;

    flash_cfg.spi_attr.data_width = UM_SPI_DATA_WIDTH_8BIT;
    flash_cfg.spi_attr.mode = UM_SPI_MODE_MASTER;
    flash_cfg.spi_attr.work_mode = UM_SPI_WORK_MODE_3;
    flash_cfg.spi_attr.clk = UM_SPI_CLK_1MHZ;
    flash_cfg.spi_attr.timeout_ms = 0;

    flash_cfg.clk_pin = UM_GPIO_NUM_30;
    flash_cfg.rxd_pin = UM_GPIO_NUM_31;
    flash_cfg.csn_pin = UM_GPIO_NUM_32;
    flash_cfg.txd_pin = UM_GPIO_NUM_33;
    memcpy(cfg, &flash_cfg, sizeof(um_spi_flash_cfg_t));

    return 0;
}
#endif