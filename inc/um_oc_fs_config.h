#ifndef __UM_OC_FS_CONFIG_H__
#define __UM_OC_FS_CONFIG_H__
#include <stdint.h>

uint32_t um_get_oc_fs_size(void);

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
uint32_t um_get_oc_external_flash_fs_start_addr(void);

uint32_t um_get_oc_external_flash_fs_size(void);
#endif


uint32_t um_get_customer_app_start_addr(void);
uint32_t um_get_customer_app_size(void);

#endif
