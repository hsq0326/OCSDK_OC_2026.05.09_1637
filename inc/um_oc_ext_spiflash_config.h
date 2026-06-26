#ifndef __UM_OC_EXT_SPIFLASH_CONFIG_H__
#define __UM_OC_EXT_SPIFLASH_CONFIG_H__
#include <stdint.h>
#include "um_spi.h"

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
typedef struct 
{
    uint8_t spi_id; //um_spi_dev_e
    uint8_t txd_pin;
    uint8_t rxd_pin;
    uint8_t clk_pin;
    uint8_t csn_pin;
    um_spi_cfg_t spi_attr;
}um_spi_flash_cfg_t;

int um_get_oc_external_flash_config(um_spi_flash_cfg_t *cfg);

#endif

#endif
