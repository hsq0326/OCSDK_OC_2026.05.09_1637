/**
 * Copyright (c) @CompanyNameMagicTag 2022-2022. All rights reserved. \n
 *
 * Description: Susong product EVB standard config \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2024-01-04, Create file. \n
 */
#ifndef PRODUCT_EVB_STANDARD_H
#define PRODUCT_EVB_STANDARD_H

/**
 * @defgroup connectivity_config_product Product
 * @ingroup  connectivity_config
 * @{
 */

#define USE_COMPRESS_LOG_INSTEAD_OF_SDT_LOG NO

#if defined(BUILD_APPLICATION_CORE)
#define SYS_DEBUG_MODE_ENABLE               YES
#else
#define SYS_DEBUG_MODE_ENABLE               NO
#endif

/**
 * @}
 */
#endif
