#include "um_oc_fs_size.h"
#include "um_oc_fs_config.h"

uint32_t um_get_oc_fs_size(void)
{
#ifdef CFG_JHL_OC_ENABLE
#ifdef SUPPORT_APP_PROGRAM_A
    return UM_OC_ACPU_DATA_LFS_SIZE - JHL_PROGRAM_FLASH_LENGTH;
#else
    return UM_OC_ACPU_DATA_LFS_SIZE;
#endif
#else
    return UM_OC_ACPU_DATA_LFS_SIZE;
#endif
}

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
uint32_t um_get_oc_external_flash_fs_size(void)
{
    return UM_OC_EXTERNAL_FLASH_LFS_SIZE;
}

uint32_t um_get_oc_external_flash_fs_start_addr(void)
{
    return UM_OC_EXTERNAL_FLASH_LFS_START_ADDR;
}
#endif

uint32_t um_get_customer_app_start_addr(void)
{
    #ifdef SUPPORT_APP_PROGRAM_A
        return (APP_PROGRAM_A_START - FLASH_START);
    #else
        return 0;
    #endif
}

uint32_t um_get_customer_app_size(void)
{
    return UM_APP_PROGRAM_A_LENGTH;
}
