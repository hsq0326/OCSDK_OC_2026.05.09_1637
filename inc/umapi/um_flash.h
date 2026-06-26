#ifndef __UM_FLASH_H__
#define __UM_FLASH_H__
#include "stdbool.h"
#include "errcode.h"


/***********************************************************************************************
函数名称：flash_do_erase_4k
功能描述: 
参数: 
  addr                                  [in]擦除的起始地址
  size                                  [in]擦除的大小，4k的倍数，最小为4k
  flashType                             [in]擦除的flash的编号，0为内部，1为外部
返回值: 
  errcode_t                                   0:成功，非0：失败
************************************************************************************************/
errcode_t flash_do_erase_4k(unsigned int addr, unsigned int size, bool flashType);


/***********************************************************************************************
函数名称：flash_do_write
功能描述: 
参数: 
  addr                                  [in]写的起始地址
  buf                                   [in]写的buffer
  size                                  [in]写到flash的长度
  flashType                             [in]写到flash的编号，0为内部，1为外部
返回值: 
  errcode_t                          0:成功，非0：失败
************************************************************************************************/
errcode_t flash_do_write(unsigned int addr, uint8_t* buf,unsigned int size, bool flashType);


/***********************************************************************************************
函数名称：flash_do_read
功能描述: 
参数: 
  addr                                  [in]读的起始地址
  buf                                   [in]读的buffer
  size                                  [in]读取的长度
  flashType                             [in]读取的flash的编号，0为内部，1为外部
返回值: 
  errcode_t                          0:成功，非0：失败
************************************************************************************************/
errcode_t flash_do_read(unsigned int addr, uint8_t* buf, unsigned int size, bool flashType);

#endif
