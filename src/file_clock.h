#ifndef __FILE_CLOCK_H__
#define __FILE_CLOCK_H__

#include "um_os.h"
#include "um_sys.h"

#ifdef __cplusplus
extern "C" {
#endif

void filemtuex_init(void);
bool file_clock(void);
void file_unclock(void);
osStatus_t get_fileMutex(void);

void log_filemtuex_init(void);
void log_file_clock(void);
void log_file_unclock(void);

void iic_clock(void);
void iic_unclock(void);

#ifdef __cplusplus
}
#endif

#endif