#include "file_clock.h"
#include "device_config.h"

static osMutexId_t FILEMutex;
static osMutexId_t I2CMutex;
uint16_t g_file_clock_timeout = 0; //互斥锁等待释放超时
void filemtuex_init(void)
{
    FILEMutex = osMutexNew(NULL);
    if(FILEMutex != NULL)
    {
        UM_DEBUG("osMutexNew create succeed \n");
    }
    I2CMutex = osMutexNew(NULL);
    if(I2CMutex == NULL)
    {
        UM_DEBUG("I2CMutex create failed\n");
    }
}
bool file_clock(void)
{
    if(osMutexAcquire(FILEMutex, 5000) != osOK)
    {
        UM_DEBUG("file_clock fail\n"); 
        return false;
    }
    g_file_clock_timeout = 100;
    // UM_DEBUG("file_clock succeed\n");
    return true;  
}
void file_unclock(void)
{
    if(FILEMutex == NULL) return;
    if(osMutexRelease(FILEMutex) != osOK)
    {
        UM_DEBUG("file_unclock fail\n");
        return ;
    }
    // UM_DEBUG("file_unclock succeed\n");
    g_file_clock_timeout = 0;
    return ;
}

osStatus_t get_fileMutex(void)
{
    osStatus_t status = osOK;
    if (FILEMutex == NULL) {
        UM_DEBUG("FILEMutex is NULL.\n");
        return osError;
    }
    status = osMutexDelete(FILEMutex);
    FILEMutex = NULL;
    UM_DEBUG("status is %d.\n", status);
    return status;
}

void iic_clock(void)
{
    if (I2CMutex == NULL) {
        return;
    }
    if (osMutexAcquire(I2CMutex, 5000) != osOK) {
        UM_DEBUG("iic_clock fail\n");
    }
}
void iic_unclock(void)
{
    if (I2CMutex == NULL) {
        return;
    }
    if (osMutexRelease(I2CMutex) != osOK) {
        UM_DEBUG("iic_unclock fail\n");
    }
}
#if 0
static osMutexId_t FILEMutex_log;
uint16_t g_log_file_clock_timeout = 0; //互斥锁等待释放超时
void log_filemtuex_init(void)
{
    FILEMutex_log = osMutexNew(NULL);
    if(FILEMutex_log != NULL)
    {
        UM_DEBUG("osMutexNew create succeed log\n");
    }
}
void log_file_clock(void)
{
    // UM_DEBUG("file_clock L---%d\n", __LINE__);
    // g_file_clock_timeout = 100;
    if(osMutexAcquire(FILEMutex_log, 5000) != osOK)
        UM_DEBUG("log_file_clock fail\n"); 
}
void log_file_unclock(void)
{
    if(osMutexRelease(FILEMutex_log) != osOK)
    {
        UM_DEBUG("log_file_unclock fail\n");
        return ;
    }
    // UM_DEBUG("log_file_unclock succeed\n");
    // g_file_clock_timeout = 0;
}
osStatus_t log_get_fileMutex(void)
{
    osStatus_t status = osOK;
    if (FILEMutex_log == NULL) {
        UM_DEBUG("FILEMutex_log is NULL.\n");
        return osError;
    }
    status = osMutexDelete(FILEMutex_log);
    FILEMutex_log = NULL;

    return status;
}
#endif