#include "device_config.h"
#include "event_log.h"
#include "tinysyscfg.h"
#include "connect_mqtt.h"
#include "file_clock.h"
#include "pcf8563.h"
#include "db.h"
#include "user.h"
#include "cJSON.h" 
#include "time.h"
#include "um_sys.h"
#include "um_uart.h"
#include "um_file.h"
#include "time.h"

#if (ENABLE_SPIFFS_TABLE)
#define DEFAULT_LOG_WR_FILENAME "/spiffs/log.db"
#define DEFAULT_LOG_CACHE_FILENAME "/spiffs/log_cache.db"//log文件表头
#elif (ENABLE_LITTLEFS_TABLE)
#define DEFAULT_LOG_WR_FILENAME "/littlefs/log.db"
#define DEFAULT_LOG_CACHE_FILENAME "/littlefs/log_cache.db"//log文件表头
#endif

#if (/*ENBALE_EVENT_LOG ||*/ ENBALE_EVENT_LOG_T)
static uint32_t s_log_count =0;
static int s_log_fd = -1;
static void log_db_fclose(void)
{
    um_fs_close(s_log_fd);
    s_log_fd = -1;
    return;
}
#if (ENABLE_EVENT_LOG_CACHE)
static int s_log_cache_fd = -1;
static void log_cache_fclose(void)
{
    um_fs_close(s_log_cache_fd);
    s_log_cache_fd = -1;
    return;
}
#endif
cache_log_t *logs;

static bool s_upload_log_flag = false;
#if (ENABLE_CHECK_FILE)
static int check_fwrite_log(FILE *filefd)
{
    int ret =0;
    uint32_t offset = 0;
    db_event_log_t s_log_data;
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(filefd, sizeof(db_table_t), SEEK_SET);
#else 
    um_fs_seek(filefd, 0, SEEK_SET);
#endif
    for(int loop=0;loop<(LOGS_MAX+1);loop++)
    {
        int readSize = fread(&s_log_data, sizeof(db_event_log_t), 1, filefd);
        if(readSize < 1)
        {
            #if (DEBUG)
            UM_DEBUG("%s-----fread user.db end.L-----%d\r\n",__func__,__LINE__);
            #endif
            offset = ftell(filefd);
            break;
        }
        if ((s_log_data.upload_flag == 0) || (s_log_data.upload_flag == 0xff))
        {
            offset = (ftell(filefd) - sizeof(db_event_log_t));
            break;
        }
    }
    #if (DEBUG)
    UM_DEBUG("%s------------------------offset:%u\r\n", __func__,offset);
    #endif
    memset(&s_log_data, 0x0, sizeof(db_event_log_t));
    um_fs_seek(filefd, offset, SEEK_SET);
    int writeSize = fwrite(&s_log_data, sizeof(db_event_log_t), 1, filefd);
    if (writeSize < 1)
    {
        UM_DEBUG("%s----fwrite logs.db failed. writeSize is %d, \n", __func__,writeSize);
        ret = -1;
    } 
    return ret;
}
#endif
/**************************************************************************************
* FunctionName   : tiny_db_logs_init()
* Description    : 日志文件初始化，并加载至日志缓存buf,logs
* EntryParameter : None
* ReturnValue    : 0:初始化成功、非0:初始化失败
**************************************************************************************/
int tiny_db_logs_init(void)
{
    int ret = 0;
    // int errNum = 0;
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
    if(s_log_fd < 0)
    {
        #if (DEBUG)
            errNum = errno;
            UM_DEBUG("%s----- open file log.db error!errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        #else
            UM_DEBUG("%s---- open file log.db error!  L---%d\r\n",__func__,__LINE__);
        #endif
    #if (ENABLE_CHECK_FILE)
        #if (ENABLE_SPIFFS_TABLE)
        int ret = esp_spiffs_check(NULL); 
        if(ret != ESP_OK)
        {
            UM_DEBUG("esp_spiffs_check is failed. ret is %d,L-----%d\r\n", ret, __LINE__);
            return -1;
        }
        #endif
        s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WB);
        if (s_log_fd < 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- open file log.db error!  L---%d\r\n",__func__,__LINE__);
            return -1;
        }
        if(check_fwrite_log(s_log_fd) != 0)
        {
            log_db_fclose();
            return -1;
        }
        log_db_fclose();
        ret = -1; 
    #else
        return -1;
    #endif
    } 
    int file_size = um_fs_filesize(DEFAULT_LOG_WR_FILENAME);
    if(file_size < 0)
    {
        UM_DEBUG("get log file size fail\n");
        log_db_fclose();
        return -1;
    }
    #if (ENABLE_CHECK_TABLE_HEADER)
    g_status->log_count = (file_size-sizeof(db_table_t))/sizeof(db_event_log_t);
    #else
    g_status->log_count = file_size/sizeof(db_event_log_t);
    #endif
    UM_DEBUG("success get filename:%s,file_size:%d,g_status->log_count:%d\n", DEFAULT_LOG_WR_FILENAME,file_size,g_status->log_count);
#if (!ENABLE_EVENT_LOG_CACHE)
    if(g_status->log_count != 0)
    {
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_log_fd, sizeof(db_table_t), SEEK_SET);
    #else
        um_fs_seek(s_log_fd, (g_status->log_count*sizeof(db_event_log_t))-sizeof(db_event_log_t), SEEK_SET);
    #endif
        db_event_log_t log1;
        int ret = um_fs_read(s_log_fd, &log1, sizeof(db_event_log_t));
        if(ret > 1)
        {
        #if 1//(WRITE_LOG_DEBUG)
            UM_DEBUG("log1.log_id: %d, card_no:%u\r\n",log1.log_id,log1.card_no);
        #endif
            g_status->m_log_id = log1.log_id+1;
            g_status->m_offset = g_status->log_count*sizeof(db_event_log_t);
            UM_DEBUG("m_log_id: %d, g_status->m_offset:%u\r\n",g_status->m_log_id,g_status->m_offset);
        }
    }
    else
    {
        g_status->m_log_id = 0;
        g_status->m_offset = 0;
    }
#endif
#if 0
#if (ENABLE_CHECK_FILE)
    else{
        log_db_fclose();
        s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
        if(s_log_fd < 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
            return -1;
        }
        if(check_fwrite_log(s_log_fd) != 0)
        {
            log_db_fclose();
        #if (ENABLE_SPIFFS_TABLE)
            int ret = esp_spiffs_check(NULL); 
            if(ret != ESP_OK)
            {
                UM_DEBUG("esp_spiffs_check is failed. ret is %d,L-----%d\r\n", ret,__LINE__);
                return -1;
            }
        #endif
            s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WB);
            if (s_log_fd < 0)
            {
                // errNum = errno;
                // UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
                return -1;
            }  
#if (ENABLE_CHECK_TABLE_HEADER)
            init_table_header(s_log_fd, DEFAULT_LOG_WR_FILENAME, sizeof(DEFAULT_LOG_WR_FILENAME), sizeof(db_event_log_t), true);    
#endif     
            ret = -1; 
        }
        else
        {
            UM_DEBUG("%s----fwrite check logs.db successful.\n", __func__);
#if (ENABLE_CHECK_TABLE_HEADER)
            if(check_table_hrader(s_log_fd, DEFAULT_LOG_WR_FILENAME, sizeof(db_event_log_t), true) != 0)
            {
                log_db_fclose();
                s_log_fd = fopen(DEFAULT_LOG_WR_FILENAME, "w");
                if (s_log_fd == NULL)
                {
                    errNum = errno;
                    UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                    return -1;
                }
                init_table_header(s_log_fd, DEFAULT_LOG_WR_FILENAME, sizeof(DEFAULT_LOG_WR_FILENAME), sizeof(db_event_log_t),true);
                ret = -1; 
            }
#endif            
        }
        log_db_fclose();
    }
#endif 
#if (ENABLE_CACHE_COUNT)
    // // log_db_fclose();
    // s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_RB);
    // if (s_log_fd < 0)
    // { 
    //     #if (DEBUG)
    //         errNum = errno;
    //         UM_DEBUG("%s---- open file logs.db error!errNum:%d, reason:%s L---[%d]\r\n",__func__,errNum,strerror(errNum), __LINE__);
    //     #else
    //         UM_DEBUG("%s---- open file log.db error!  L---%d\r\n",__func__,__LINE__);
    //     #endif
    //     return -1;
    // }
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_log_fd, sizeof(db_table_t), SEEK_SET);
    #endif 
    g_status->log_count = 0;
    db_dev_info_get()->log_count = 0;   
    for (int i = 0; i < (LOGS_MAX); i++)
    {
        int readSize = um_fs_read(s_log_fd, &log1, sizeof(db_event_log_t));
    #if (WRITE_LOG_DEBUG)
        UM_DEBUG("log1[%d].upload_flag: %d, event_type:%d\r\n", i,log1.upload_flag,log1.event_type);
    #endif
        if((readSize == 0) && (((i+1)*sizeof(db_event_log_t)) >= (uint32_t)file_size))
        {
            UM_DEBUG("read logs file end.");
            UM_DEBUG(" read logs fail filename:%s", DEFAULT_LOG_WR_FILENAME);
            break;
        }
        if((log1.upload_flag != 0) && (log1.upload_flag != 0xff) && (readSize > 1))
        {
           g_status->log_count++; 
           db_dev_info_get()->log_count++;
        }
        memset(&log1, 0x0, sizeof(db_event_log_t));
    }
    #if 1//(WRITE_LOG_DEBUG)
    UM_DEBUG("%s-----> g_status->log_count is %d,db_dev_info_get()->log_count is %d \r\n",__func__, g_status->log_count,db_dev_info_get()->log_count);
    #endif
#endif
#endif
    log_db_fclose();
    #if ENABLE_EVENT_LOG_CACHE
    {
        cache_log_t i_cache_data;
        if(s_log_cache_fd > 0)
        {
            UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
            log_cache_fclose();
        }
        s_log_cache_fd = um_fs_open(DEFAULT_LOG_CACHE_FILENAME, UM_FS_WRB);
        if(s_log_cache_fd < 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- open file log_cache.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- open file log_cache.db error! L---%d\r\n",__func__,__LINE__);
            return -1;
        }  
        #if (ENABLE_CACHE_COUNT)
        if(g_status->log_count == 0)
        #else
        if(db_dev_info_get()->log_count == 0)
        #endif
        {
            int readSize = um_fs_read(s_log_cache_fd, &i_cache_data, sizeof(cache_log_t));
            if(readSize < 1)//if(readSize<sizeof(db_user_t))
            {
                #if (DEBUG)
                    int ret = feof(s_log_cache_fd);
                    UM_DEBUG("%s-----fread log_cache.db failed.ret is %d  L----%d\r\n", __func__,ret,__LINE__);//ret 为非0值，则表示文件结束
                #else
                    UM_DEBUG("%s-----fread log_cache.db failed.ret is %d  L----%d\r\n", __func__,ret,__LINE__);
                #endif
            }
            #if (WRITE_LOG_DEBUG)
                UM_DEBUG("i_cache_data.m_log_id: %u, i_cache_data.m_offset: %u\r\n", i_cache_data.m_log_id, i_cache_data.m_offset);
            #endif
            
            memset(&i_cache_data, 0x0, sizeof(cache_log_t));
            um_fs_seek(s_log_cache_fd, 0, SEEK_SET);
            readSize = um_fs_write(s_log_cache_fd, &i_cache_data, sizeof(cache_log_t));
            if(readSize < 1 )
            {
                UM_DEBUG("%s-----fwrite log_cache.db failed.readSize is %d  L----%d\r\n", __func__,readSize,__LINE__);
            }               
        }
        log_cache_fclose(); 
    }
        #endif
    // if(s_log_fd > 0)
    // {
    //     UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
    //     log_db_fclose();
    // }
    // s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB);
    // if(s_log_fd < 0)
    // {
    //     UM_DEBUG("open file log.db error! L---%d\r\n",__LINE__);
    //     return -1;
    // }  
    // log_db_fclose();
    return ret;
}
uint32_t get_min_value(uint32_t len, cache_log_t *data)
{
    unused(len);
    uint32_t index = 0; 
#if (ENABLE_EVENT_LOG_CACHE)
 	// int min_value = ENVENT_LOG_ID_MAX;
    // cache_log_t cache_data;
    // static FILE * s_log_cache = NULL;
    // int errNum = 0;
    if(s_log_cache_fd > 0)
    {
        UM_DEBUG("s_log_cache_fd is not null! L---%u\r\n",__LINE__);
        log_cache_fclose();  
    }
    s_log_cache_fd = um_fs_open(DEFAULT_LOG_CACHE_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);    
    if(s_log_cache_fd < 0)
    {
        
        #if (DEBUG)
            errNum = errno;
            UM_DEBUG("%s-----open log_cache.db failed. errNum:%d, reason:%s  L----%d\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
            UM_DEBUG("%s---- open file log_cache.db error! L---%d\r\n",__func__,__LINE__);
        #endif
        return 0;
    }
    int readSize = um_fs_read(s_log_cache_fd, data, sizeof(cache_log_t));
    if(readSize < 1)
    {
        
        #if (WRITE_LOG_DEBUG) 
            int ret = feof(s_log_cache_fd);
            UM_DEBUG("%s----- fread file logcache.db error! ret is %d L---%d\r\n",__func__,ret,__LINE__);//ret 为非0值，则表示文件结束
        #else
            UM_DEBUG("%s----- fread file logcache.db error! L---%d\r\n",__func__,__LINE__);
        #endif
        data->m_log_id =0;
        #if (ENABLE_CHECK_TABLE_HEADER)
        data->m_offset = 0 + sizeof(db_table_t);
        #else
        data->m_offset = 0;
        #endif
    }
    #if (WRITE_LOG_DEBUG)
        UM_DEBUG("%s------ data.m_log_id: %u data.m_offset:%u L-----%d\r\n", __func__, data->m_log_id, data->m_offset, __LINE__);
    #endif
    #if (ENABLE_CHECK_TABLE_HEADER)
    if(data->m_offset >= ((LOGS_MAX-1)*(sizeof(db_event_log_t)) + sizeof(db_table_t)) )
    {
        data->m_offset = 0 + sizeof(db_table_t);
    }
    else
    {
        if(g_status->log_count == 0)
        {
            data->m_offset = 0 + sizeof(db_table_t);
        }
        else
        {
            data->m_offset += sizeof(db_event_log_t);
        }
    }
    #else
    if(data->m_offset >= ((LOGS_MAX-1)*(sizeof(db_event_log_t))) )
    {
        data->m_offset = 0;
    }
    else
    {
        if(g_status->log_count == 0)
        {
            data->m_offset = 0;
        }
        else
        {
            data->m_offset += sizeof(db_event_log_t);
        }
    }
    #endif
    index = data->m_offset;
    data->m_log_id++; 
    if(data->m_log_id % 256 == 0) 
    {
        data->m_log_id++; 
    }  
    #if (WRITE_LOG_DEBUG)
    UM_DEBUG("2222222222%s------ data.m_log_id: %u data.m_offset:%u L-----%d\r\n", __func__, data->m_log_id, data->m_offset, __LINE__);
    UM_DEBUG("%s------ data.m_log_id: %u data.m_offset:%u L-----%d\r\n",  __func__, data->m_log_id, data->m_offset, __LINE__);
    #endif
    um_fs_seek(s_log_cache_fd, 0, SEEK_SET);
    int cache_log_size = um_fs_write(s_log_cache_fd, data, sizeof(cache_log_t));
    if(cache_log_size < 1 )
    {
        #if (WRITE_LOG_DEBUG)
            UM_DEBUG("%s-----fwrite log_cache.db failed.cache_log_size is %d  L----%d\r\n", __func__,cache_log_size,__LINE__);
        #else
            UM_DEBUG("%s-----fwrite log_cache.db failed.  L----%d\r\n", __func__,__LINE__);
        #endif 
    }          
    // fflush(s_log_cache_fd);
    // fsync(fileno(s_log_cache_fd));
    log_cache_fclose();
#else
    data->m_log_id = g_status->m_log_id;
    data->m_offset = g_status->m_offset;
    index = data->m_offset;
#endif
    return index;
}
/**************************************************************************************
* FunctionName   : fdb_event_log_append_cb()
* Description    : 添加记录，查找相应的位置并保存至文件中
* EntryParameter : None
* ReturnValue    : 0:成功、其他:失败
**************************************************************************************/
int fdb_event_log_append_cb(uint8_t event, uint32_t cardno,uint64_t uid/*,cache_log_t *cachebuf*/, int filefd, cache_log_t cache_data)
{
    if(/*NULL == cachebuf ||*/ 0 > filefd)
    {
        return -1;
    } 
    int ret_status = 0;
    db_event_log_t log ;//= {0}; 
    uint32_t index_offset = 0;//get_min_value(LOGS_MAX,&max_id);
#if (WRITE_LOG_DEBUG)
    int max_id = 0;
    max_id = cache_data.m_log_id;
#endif
    index_offset = cache_data.m_offset;
    memset(&log, 0x0, sizeof(db_event_log_t));
    #if (RTC)
	struct tm event_time;
	log.time = rtc_get_time_pcf8563(&event_time);
    #else
    log.time = um_rtc_get_timezone();
	#endif
    // log.result = result;
	// log.event_type = event;
    // log.upload_flag = 0;
    log.event_type = event;
    log.card_no = cardno;
    log.user_id = uid;
    log.upload_flag = FDB_TSL_WRITE;
    #if (WRITE_LOG_DEBUG)
    UM_DEBUG("add envent_log   index_offset: %u |  max_id:%u\r\n",index_offset,max_id);
    #endif
    log.log_id = cache_data.m_log_id;
    ret_status = 0;
    // 跳转到指定偏移位置写数据
    // if(offset > 1)
    {
        um_fs_seek(filefd, index_offset, SEEK_SET);
        {
            int log_size = um_fs_write(filefd, &log, sizeof(db_event_log_t));
            if(log_size < 1 )
            {
                #if (DEBUG)
                    UM_DEBUG("############## fwrite fail log_size is %d, [L]---%u\n", log_size,__LINE__);
                #else
                    UM_DEBUG("%s-----fwrite log.db failed.  L----%d\r\n", __func__,__LINE__);
                #endif
                ret_status = -1; 
                return ret_status; 
            }   
        }
        #if (ENABLE_CACHE_COUNT)
        if((g_status->log_count) < (LOGS_MAX))
        #else
        if((db_dev_info_get()->log_count)< LOGS_MAX)
        #endif
        {
            // db_dev_info_get()->log_count++;
            g_status->log_count++;
            #if (WRITE_LOG_DEBUG)
            UM_DEBUG("########################db_dev_info_get()->log_count = %u\n",g_status->log_count);
            #endif
        }
        #if (WRITE_LOG_DEBUG)
        UM_DEBUG("%s,db_dev_info_get()->log_count: %u,g_status->log_count:%d\r\n", __func__, db_dev_info_get()->log_count, g_status->log_count);
        #endif    
    }
    // else
    //     ret_status = -1;
    // bzero(&log, sizeof(device_event_log)); 
    return ret_status;
}

/**************************************************************************************
* FunctionName   : fdb_event_log_append()
* Description    : 打开日志文件，并添加记录至相应文件的位置。
* EntryParameter : None
* ReturnValue    : true:成功、false:失败
**************************************************************************************/
bool fdb_event_log_append(uint8_t event, uint32_t cardno, uint64_t uid/*, cache_log_t *cachebuf*/)
{
    int32_t ret = -1;
    cache_log_t cache_data;//= {0};
    #if (WRITE_LOG_DEBUG)
    UM_DEBUG("%s---->cardno:%u, L---%u\r\n",__func__,cardno,__LINE__);
    #endif
    if (!file_clock()) {
        return false;
    }
    #if (WRITE_LOG_DEBUG)
        uint32_t offset = get_min_value(LOGS_MAX, &cache_data);
        UM_DEBUG("fdb_event_log_append-> cache_data.m_log_id: %u, cache_data.m_offset: %u\r\n",cache_data.m_log_id, cache_data.m_offset);
    #else
        get_min_value(LOGS_MAX, &cache_data);
    #endif
    // int errNum = 0;
    if(s_log_fd > 0)
    {
        UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
        log_db_fclose();
    }
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if(s_log_fd < 0)
    {
        #if (DEBUG)
        errNum = errno;
        UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        #endif
        UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
        file_unclock();
        return false;
    }  
#if DEBUG
    um_fs_seek(s_log_fd, 0, SEEK_END);                    
    len = ftell(s_log_fd);                           
    um_fs_seek(s_log_fd, 0, SEEK_SET);
    UM_DEBUG("%s----->  logs.db len is %u, L-----%d\r\n", __func__, len, __LINE__);
#endif
#if (WRITE_LOG_DEBUG)
    UM_DEBUG("%s----- cache_data.m_offset:%d,L-----%d \r\n",__func__, cache_data.m_offset ,__LINE__);
#endif
    ret = fdb_event_log_append_cb(event, cardno, uid,/*cachebuf,*/ s_log_fd, cache_data);
#if (WRITE_LOG_DEBUG)
    UM_DEBUG("fdb_event_log_append: ret is %d    [L]---%u\r\n",ret,__LINE__);
#endif
    log_db_fclose();
    file_unclock();
#if 1//(WRITE_LOG_DEBUG)
    UM_DEBUG("%s: ret is %d, g_status->log_count:%d\r\n", __func__, ret, g_status->log_count);
#endif
    if(ret == 0)
    {
        g_status->m_log_id++;
        g_status->m_offset = g_status->m_offset + sizeof(db_event_log_t);
        s_upload_log_flag = true;
        return true;
    }       
    return false;
}
#if 0
static uint8_t ble_log_type_converion(uint8_t type)
{
    uint8_t type_res = 0;
    if(type == EVENT_PHONE_OPEN)
    {
        type_res = BLE_ENEVT & 0x7f;
    }
    else if(type == EVENT_BLUETOOTH_EXPIRED)
    {
        type_res = BLE_ENEVT | (0x01 <<7);
    }
    else if(type == EVENT_OK || type==EVENT_DOOR_KEEP_OPEN_OK)//刷卡开门成功
    {
        type_res = CARD_EVNET & 0x7f;
    }
    else if(type==EVENT_VF_ILLEGAL || type== EVENT_ILLEGALTIME_ERROR || type==EVENT_NORIGHT_ERROR || type==EVENT_EMERGENCY_CLOSE || type==EVENT_CARD_CLONE_ERR)//刷卡开门失败
    {
        type_res = CARD_EVNET | (0x01 <<7);
    }
    else if(type==EVENT_TEMPPASSWORD) //临时密码开门
    {
        type_res = PWD_EVENT & 0x7f;
    }
    else if(type==EVENT_PASSWORD_ERROR || type==EVENT_GUEST_PASSWORD_UNEXPIRED || type==EVENT_GUEST_PASSWORD_EXPIRED || type==EVENT_GUEST_PASSWORD_FAILED)//密码开门失败
    {
        type_res = PWD_EVENT | (0x01 <<7);
    }
    else if(type==EVENT_COMMOPENDOOR) //远程开门
    {
        type_res = NET_EVENT & 0x7f;
    }
    else if(type==EVENT_BUTTON_PRESS) //出门开关开门
    {
        type_res = BUT_EVENT & 0x7f;
    }
    #if (FINGER != FINGER_NONE)
    else if(type==EVENT_FINGER_OK)
    {
        type_res = FINGER_EVENT & 0x7f;
    }
    else if(type==EVENT_FINGER_ERROR)
    {
        type_res = FINGER_EVENT | (0x01 <<7);
    }
    #endif
    #if READ_2D_BARCODE
    else if(type == EVENT_QRCODE_OK) // 二维码验证成功
    {
        type_res = QRCODE_EVEVT & 0x7f;
    }
    else if(type == EVENT_QRCODE_FAIL) //二维码验证失败
    {
        type_res = QRCODE_EVEVT | (0x01 <<7);
    }
    #endif
    else if(type==EVENT_SUPPERPASSWORD_OK)//固定密码开门
    {
        type_res = ADMIN_PWD_EVENT & 0x7f;
    }
    else if(type==ECENT_PW_OPENDOOR)  //个人密码开门成功
    {
        type_res = USER_PWD_EVENT & 0x7f;   
    }
    else if(type == EVENT_IDENTIY_CARD_OK)
    {
        type_res = CARD_B_ENEVT & 0x7f;  
    }
     else if(type == EVENT_IDENTIY_CARD_FAILED)
    {
        type_res = CARD_B_ENEVT | (0x01 <<7);  
    }
    else
    {
        type_res = DEFAULT_EVENT | (0x01 <<7); 
    }
    return type_res;
}
#endif
/**************************************************************************************
* FunctionName   : clean_event_log()
* Description    : 清空日志
* EntryParameter : None
* ReturnValue    : None
**************************************************************************************/
COMM_RET clean_event_log(void)
{
    // int errNum = 0;
    s_log_count = 0; //清楚缓存log计数
    if (!file_clock()) {
        return ERROR_DB;
    }
#if (ENABLE_EVENT_LOG_CACHE)
    if(s_log_cache_fd > 0)
    {
        UM_DEBUG("s_log_cache_fd is not null! L---%u\r\n",__LINE__);
        log_cache_fclose();  
    }
    s_log_cache_fd = um_fs_open(DEFAULT_LOG_CACHE_FILENAME, UM_FS_WB);
    if(s_log_cache_fd < 0)
    {
        // errNum = errno;
        // UM_DEBUG("%s---- open file log_cache.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file log_cache.db error! L---%d\r\n",__func__,__LINE__);
        int ret = um_fs_delete(DEFAULT_LOG_CACHE_FILENAME);
        if(ret != 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- remove file log_cache.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            #if (TINYDB_LOG_DEBUG)
            UM_DEBUG("%s---- remove file log_cache.db error! L---%d\r\n",__func__,__LINE__);
            #endif
            file_unclock();
            return ERROR_DB;
        }
        else
        {
            UM_DEBUG("%s---- remove file log_cache.db success! L----%d\r\n",__func__, __LINE__);
            s_log_cache_fd = um_fs_open(DEFAULT_LOG_CACHE_FILENAME, UM_FS_WB);
            if(s_log_cache_fd < 0)
            {
                // errNum = errno;
                // UM_DEBUG("%s---- open file log_cache.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- open file log_cache.db error! L---%d\r\n",__func__,__LINE__);
                file_unclock();
                return ERROR_DB;
            }
        }
    }  
    log_cache_fclose();
#endif
    if(s_log_fd > 0)
    {
        UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
        log_db_fclose();
    }
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WB);
    if(s_log_fd < 0)
    {
        // errNum = errno;
        // UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
        int ret = um_fs_delete(DEFAULT_LOG_WR_FILENAME);
        if(ret != 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- remove file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            #if (TINYDB_LOG_DEBUG)
            UM_DEBUG("%s---- remove file log.db error! L---%d\r\n",__func__,__LINE__);
            #endif
            file_unclock();
            return ERROR_DB;
        }
        else
        {
            UM_DEBUG("%s---- remove file log.db success! L----%d\r\n",__func__, __LINE__);
            s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WB);
            if(s_log_fd < 0)
            {
            //     errNum = errno;
            //     UM_DEBUG("%s---- open file log.db error! errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
                file_unclock();
                return ERROR_DB;
            }
        }
    }
    // memset(logs, 0, LOGS_MAX*sizeof(cache_log_t));
    // db_dev_info_get()->log_count = 0;
    g_status->log_count = 0;
    g_status->m_log_id = 0;
    g_status->m_offset = 0;
    s_upload_log_flag = false;
#if (ENABLE_CHECK_TABLE_HEADER)  
    init_table_header(s_log_fd, DEFAULT_LOG_WR_FILENAME, sizeof(DEFAULT_LOG_WR_FILENAME), sizeof(db_event_log_t), true);
#endif
    log_db_fclose();
    file_unclock();
    return ERROR_OK;
}
#if (MQTT)
/**************************************************************************************
* FunctionName   : comm_unuploaded_event_log_read_cb()
* Description    : 循环遍历logs中的所有记录，找出与当前current_state相同状态属性的记录。
* EntryParameter : None
* ReturnValue    : true:查找到相关状态的日志、false:无记录
**************************************************************************************/
bool comm_unuploaded_event_log_read_cb(fdb_tsl_status current_state, bool change_state, int filefd, db_event_log_t *log_data, uint32_t *offset)
{
    if(0 > filefd)
    {
        return false;
    }
    bool ret_status = false;
	do
    {
        #if (DEBUG)
        // UM_DEBUG("comm_unuploaded_event_log_read_cb()  g_log_count: %u\r\n",g_log_count);
        #endif
        // db_event_log_t log;
        /* 查找出 对应状态的 记录 */
        #if (ENABLE_CACHE_COUNT)
        for(int loop=0; loop<(g_status->log_count+1); loop++)
        #else
        for(int loop=0; loop<db_dev_info_get()->log_count; loop++)
        #endif
        {
            // int readSize = fread(&log, sizeof(db_event_log_t), 1, filefd);
            int readSize = um_fs_read(filefd, log_data, sizeof(db_event_log_t));
            if(readSize < 1)
            {
                // int ret = feof(filefd); //关闭该打印，轮询上传记录至最后一条后，每次读取至文件末尾都会打印该信息
                // #if (READ_LOG_DEBUG)
                // UM_DEBUG("############## fread() loop is %d\r\n", loop);    
                // UM_DEBUG("%s----- fread log.db failed. ret is %d. L-----%d\r\n", __func__,ret,__LINE__);//ret 为非0值，则表示文件结束
                // #else
                // UM_DEBUG("%s----- fread log.db failed. ret is %d.loop is %d. L-----%d\r\n", __func__,ret,loop,__LINE__);
                // #endif
                break;
            }
            #if (DEBUG)
            // UM_DEBUG("loop:%d, log.upload_flag: %u  current_state: %u  [L]----%u\r\n",loop, log.upload_flag, current_state, __LINE__); 
            #endif
            if (current_state == log_data->upload_flag)
            {         
                #if 0      //在线上传记录时，无需缓存到log_buf,避免干扰离线读取记录
                /* 存储记录到buf */
                // UM_DEBUG("log_count = %u\n",log_count);
                log_buf[log_count*16+8+1] = log.log_id; 		// 序列号，不能为256的整数倍，否则app会解析错误
                // UM_DEBUG("comm_unuploaded_event_log_read_cb log.log_id = %u\n",log.log_id);
                memcpy(log_buf+log_count*16+8+2, &log.event_type, 1);
                // UM_DEBUG("comm_unuploaded_event_log_read_cb log.event_type = %u\n",log.event_type);    
                // UM_DEBUG("comm_unuploaded_event_log_read_cb log_buf[%d] = %u\n",log_count*16+8+2,log_buf[log_count*16+8+2]);  
                int8_t event_type = log.event_type;
                
                if (EVENT_PHONE_OPEN == event_type)
                {
                    memcpy_with_netorder(log_buf+log_count*16+8+3, &log.user_id, 5);
                }
                else
                {
                    // 注意，log.data为5字节数据，且有效为在高地址,所以此处+8
                    memcpy(log_buf+log_count*16+8+8, &log.card_no, 4);
                }
                // 说明：MDK中gmtime函数运行不正常，所以使用localtime计算,需先把时间戳+8hour
                // time_t ts = tsl->time + (8 * 60 * 60);
                // UM_DEBUG("comm_unuploaded_event_log_read_cb log_buf[%d] = %u\n",log_count*16+8+8,log_buf[log_count*16+8+8]);  
                uint32_t ts = log.time +(8 * 60 * 60);
                // logs[loop].time += (8 * 60 * 60);
                struct tm *t1 = localtime((long *)&ts);  
                time_t time = (
                                (((t1->tm_year + 1900 - 2000) & 0x3fL)  << 26) 	| // 注意最大支持到2064年
                                (((t1->tm_mon + 1) 			  & (0xfL)) << 22) 	|
                                (((t1->tm_mday) & (0x1fL)) 				<< 17)	|
                                (((t1->tm_hour) & (0x1fL)) 				<< 12)	|
                                (((t1->tm_min)	& (0x3fL)) 				<< 6)	|
                                ((t1->tm_sec)	& (0x3fL))
                              );
                
                memcpy(log_buf+log_count*16+8+12, &time, 4);
                #else
                    // uint32_t ts = log_data->time;// + (8 * 60 * 60);
                    // struct tm *t1 = localtime((long *)&ts); 
                #endif
                /* 将日志状态更改为已上传 */
                if (change_state)
                {
                    #if 0
                    log_data->upload_flag = FDB_TSL_DELETED;//FDB_TSL_DELETED;
                    #if (ENABLE_CHECK_TABLE_HEADER)
                        uint32_t offset = loop*(sizeof(db_event_log_t)) + sizeof(db_table_t);
                    #else
                        uint32_t offset = loop*(sizeof(db_event_log_t));
                    #endif
                    #if (READ_LOG_DEBUG)
                    UM_DEBUG("%s, offset:%u\r\n",__func__,offset);
                    #endif 
                    um_fs_seek(filefd, offset, SEEK_SET);
                    {
                        int log_size = fwrite(log_data, sizeof(db_event_log_t), 1, filefd);
                        if(log_size < 1 )
                        {
                            #if (READ_LOG_DEBUG)
                            UM_DEBUG("%s-----fwrite log.db failed.log_size is %d  L----%d\r\n", __func__,log_size,__LINE__);
                            #else
                            UM_DEBUG("%s-----fwrite log.db failed.log_size is %d  L----%d\r\n", __func__,log_size,__LINE__);
                            #endif                            
                            ret_status = false; 
                        }                      
                    }
                    #else
                        #if (ENABLE_CHECK_TABLE_HEADER)
                            *offset = loop*(sizeof(db_event_log_t)) + sizeof(db_table_t);
                        #else
                            *offset = loop*(sizeof(db_event_log_t));
                        #endif 
                    #endif
                }
                // if(MQTT_connect_flag)
                //     upload_event_log(log.card_no, log.user_id, 200, 1, log.event_type, t1, log.log_id);
                /* 本次读取条数 */
                // log_count++;
                // UM_DEBUG("comm_unuploaded_event_log_read_cb log_count = %u\n",log_count);
                ret_status = true;

                break;
            }
            #if (READ_LOG_DEBUG)
            // UM_DEBUG("loop:%d, logs.time: %u  [L]----%u\r\n",loop, log.time, __LINE__); 
            #endif
        }

        #if (READ_LOG_DEBUG)
        // UM_DEBUG("comm_unuploaded_event_log_read_cb()  g_log_count: %u, log_count: %u   \r\n",g_log_count,log_count);
        #endif
    } while (0);
	return ret_status;
}

/**************************************************************************************
* FunctionName   : comm_unuploaded_event_log_read()
* Description    : 筛查当前日志状态属性为current_state的记录，并保存至log_buf中
* EntryParameter : None
* ReturnValue    : true:查找到相关状态的日志、false:无记录
**************************************************************************************/
bool comm_unuploaded_event_log_read(fdb_tsl_status current_state, bool change_state,int filefd, db_event_log_t *log_data, uint32_t *offset)
{
    if(0 > filefd)
    {
        return false;
    }	
	// memset(log_buf, 0, sizeof(log_buf));//在线上传记录时，无需使用log_buf进行缓存，清空该缓存区会导致蓝牙读取记录时异常。
    bool ret = comm_unuploaded_event_log_read_cb(current_state, change_state, filefd, log_data, offset);

    if(!ret)//当前查找的状态属性无记录时
    {
        return false;
    } 
	return ret;
}

/**************************************************************************************
* FunctionName   : comm_get_once_log()
* Description    : 获取单次开门日志并上传服务器
* EntryParameter : 
* ReturnValue    : None
**************************************************************************************/
#if 1
void comm_get_once_log(void)
{
    if(g_status->g_mqtt_state == 0 || (!s_upload_log_flag))//mqtt未成功连接时，返回，不上传记录
    {
        #if (DEBUG)
        UM_DEBUG("comm_get_once_log---->MQTT not connected L---%u\r\n",__LINE__);
        #endif
        return ;
    }
    db_event_log_t log;
    uint32_t offset = 0;
    bool has_log = false;
    // 1. 获取锁，读取日志
    if (!file_clock()) {
        return ;
    }
    if(s_log_fd >= 0)
    {
        UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
        log_db_fclose();
    }
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_RB);
    if(s_log_fd < 0)
    {
        UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
        file_unclock();
        return ;
    }   
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_log_fd, sizeof(db_table_t), SEEK_SET);
    #else
	    um_fs_seek(s_log_fd, 0, SEEK_SET);
    #endif
    memset(&log, 0x0, sizeof(db_event_log_t));
    has_log = comm_unuploaded_event_log_read(FDB_TSL_WRITE, true, s_log_fd, &log, &offset);
    log_db_fclose();
    file_unclock();  
    
    if (!has_log)
    {
        s_upload_log_flag = false;
        return;
    } 
    // 2. 无锁状态下上传（可能耗时）
    time_t ts = log.time;
    struct tm *t1 = localtime(&ts);
    if(upload_event_log(log.card_no, log.user_id, 200, 1, log.event_type, t1, log.log_id) != 0) {
        UM_DEBUG("Failed to upload log.\r\n");
        return;
    }
    // 3. 重新获取锁，更新状态
    if (!file_clock()) {
        return ;
    }
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB);
    if(s_log_fd >= 0) {
        log.upload_flag = FDB_TSL_DELETED;
        um_fs_seek(s_log_fd, offset, SEEK_SET);
        um_fs_write(s_log_fd, &log, sizeof(db_event_log_t));
        log_db_fclose();
    }
    file_unclock();

    #if 0
	if (comm_unuploaded_event_log_read(FDB_TSL_WRITE, true, s_log_fd, &log, &offset)) 		    // 2. 获取未上传服务器的记录
	{
        // ble_event_log_read_ack(s_log_fd,true);
        log_db_fclose();
        file_unclock();
    #if 0//(READ_LOG_DEBUG)
        printf("--------------------------------------------------------------\r\n");
        printf("%s------> log.time:%d,log.upload_flag:%d,log.log_id:%u,log.user_id:%u,log.card_no:%u.\r\n",__func__,log.time,log.upload_flag,log.log_id,log.user_id,log.card_no);
        printf("--------------------------------------------------------------\r\n");
    #endif
        time_t  ts = log.time;// + (8 * 60 * 60);
        struct tm *t1 = localtime(&ts); 
        if(upload_event_log(log.card_no, log.user_id, 200, 1, log.event_type, t1, log.log_id) == 0)
        {
            if (!file_clock()) {
                return ;
            }
            if(s_log_fd > 0)
            {
                UM_DEBUG("s_log_fd is not null! L---%u\r\n",__LINE__);
                log_db_fclose();
            }
            s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB);
            if(s_log_fd < 0)
            {
                UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
                file_unclock();
                return ;
            }  
            log.upload_flag = FDB_TSL_DELETED;
        #if 0//(READ_LOG_DEBUG)
            UM_DEBUG("--------------------------------------------------------------\r\n");
            UM_DEBUG("%s------> log.time:%d,log.upload_flag:%d,log.log_id:%u,log.user_id:%u,log.card_no:%u.\r\n",__func__,log.time,log.upload_flag,log.log_id,log.user_id,log.card_no);
            UM_DEBUG("--------------------------------------------------------------\r\n");
        #endif
            um_fs_seek(s_log_fd, offset, SEEK_SET);
            int log_size = um_fs_write(s_log_fd, &log, sizeof(db_event_log_t));
            if(log_size < 1 )
            {
            #if (READ_LOG_DEBUG)
                UM_DEBUG("%s-----fwrite log.db failed.log_size is %d  L----%d\r\n", __func__,log_size,__LINE__);
            #endif                            
            } 
            log_db_fclose();
            file_unclock();                     
        }
        else{
            UM_DEBUG("%s------> Failed to upload log.\r\n", __func__);
        }
		return ;
	}
	#if (READ_LOG_DEBUG)
    // UM_DEBUG("No record   [L]------%u\r\n",__LINE__);
    #endif
    log_db_fclose();
    file_unclock();
    #endif
}
#endif

#if 0  //单条记录入队以及上传 - 方案A（修复版）
// event_log.c - 队列实现
static log_upload_queue_t s_upload_queue = {0};
static osSemaphoreId_t s_upload_sem = NULL;  // 新增：信号量通知

void log_upload_queue_init(void) {
    memset(&s_upload_queue, 0, sizeof(s_upload_queue));
    s_upload_queue.queue_mutex = osMutexNew(NULL);
    s_upload_sem = osSemaphoreNew(10, 0, NULL);  // 最大计数10，初始0
    
    if(s_upload_queue.queue_mutex == NULL || s_upload_sem == NULL) {
        UM_DEBUG("Failed to create queue objects\n");
    }
}

bool log_upload_queue_push(db_event_log_t *log, uint32_t offset) {
    if(log == NULL) return false;
    
    osMutexAcquire(s_upload_queue.queue_mutex, osWaitForever);
    
    uint8_t idx;
    
    if(s_upload_queue.count >= MAX_LOG_UPLOAD_QUEUE) {
        // 【修复1】队列满时覆盖最旧数据（head位置）
        UM_DEBUG("Queue full, overwriting oldest log at head=%d\n", s_upload_queue.head);
        idx = s_upload_queue.head;
        s_upload_queue.head = (s_upload_queue.head + 1) % MAX_LOG_UPLOAD_QUEUE;
        // count保持不变（覆盖）
    } else {
        // 正常入队
        idx = s_upload_queue.tail;
        s_upload_queue.tail = (s_upload_queue.tail + 1) % MAX_LOG_UPLOAD_QUEUE;
        s_upload_queue.count++;
    }
    
    // 存储数据
    memcpy(&s_upload_queue.items[idx].log, log, sizeof(db_event_log_t));
    s_upload_queue.items[idx].offset = offset;
    s_upload_queue.items[idx].valid = true;
    s_upload_queue.items[idx].timestamp = osKernelGetTickCount();
    
    UM_DEBUG("Log pushed to queue[%d], count=%d\n", idx, s_upload_queue.count);
    osMutexRelease(s_upload_queue.queue_mutex);
    
    // 【修复2】通知上传任务
    osSemaphoreRelease(s_upload_sem);
    return true;
}

bool log_upload_queue_pop(log_upload_item_t *item) {
    if(item == NULL) return false;
    
    osMutexAcquire(s_upload_queue.queue_mutex, osWaitForever);
    
    if(s_upload_queue.count == 0) {
        osMutexRelease(s_upload_queue.queue_mutex);
        return false;
    }
    
    uint8_t idx = s_upload_queue.head;
    memcpy(item, &s_upload_queue.items[idx], sizeof(log_upload_item_t));
    s_upload_queue.items[idx].valid = false;
    
    s_upload_queue.head = (s_upload_queue.head + 1) % MAX_LOG_UPLOAD_QUEUE;
    s_upload_queue.count--;
    
    UM_DEBUG("Log popped from queue[%d], remain=%d\n", idx, s_upload_queue.count);
    osMutexRelease(s_upload_queue.queue_mutex);
    return true;
}

void comm_get_once_log(void) {
    // 【优化】批量读取最多5条到队列
    if(g_status->g_mqtt_state == 0 || g_status->g_upload_log_flag == 0) {
        #if (DEBUG)
        UM_DEBUG("comm_get_once_log---->MQTT not connected L---%u\r\n",__LINE__);
        #endif
        return;
    }
    
    uint8_t read_count = 0;
    
    // 批量读取（持锁 < 50ms）
    if (!file_clock()) {
        return ;
    }
    
    if(s_log_fd >= 0) {
        log_db_fclose();
    }
    
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_RB);
    if(s_log_fd < 0) {
        UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
        file_unclock();
        return;
    }
    
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_log_fd, sizeof(db_table_t), SEEK_SET);
    #else
        um_fs_seek(s_log_fd, 0, SEEK_SET);
    #endif
    
    // 循环读取最多5条
    for(uint8_t i = 0; i < 5; i++) {
        db_event_log_t log;
        uint32_t offset;
        
        if(comm_unuploaded_event_log_read(FDB_TSL_WRITE, true, s_log_fd, &log, &offset)) {
            // 无锁入队（push内部有加锁）
            if(log_upload_queue_push(&log, offset)) {
                read_count++;
            }
        } else {
            break;
        }
    }
    
    log_db_fclose();
    file_unclock();
    
    if(read_count == 0) {
        g_status->g_upload_log_flag = 0;
    } else {
        UM_DEBUG("Batch read %d logs to queue\n", read_count);
    }
}

void log_upload_task(void *argument) {
    unused(argument);
    log_upload_item_t item;
    
    while(1) {
        // 检查MQTT连接
        if(g_status->g_mqtt_state == 0) {
            osDelay(1000);
            continue;
        }
        
        // 【修复3】等待信号量或超时（2秒）
        osSemaphoreAcquire(s_upload_sem, 2000);
        
        // 从队列取日志
        if(!log_upload_queue_pop(&item)) {
            continue;  // 信号量触发但队列为空（覆盖导致）
        }
        
        UM_DEBUG("Processing queued log, log_id=%u\n", item.log.log_id);
        
        // 无锁上传（可能耗时）
        time_t ts = item.log.time;
        struct tm *t1 = localtime(&ts);
        
        int upload_ret = upload_event_log(
            item.log.card_no, 
            item.log.user_id, 
            200, 
            1, 
            item.log.event_type, 
            t1, 
            item.log.log_id
        );
        
        if(upload_ret != 0) {
            // 【修复4】上传失败，重新入队
            UM_DEBUG("Failed to upload log, re-queue for retry\n");
            log_upload_queue_push(&item.log, item.offset);
            osDelay(1000);  // 失败时多等待
            continue;
        }
        
        UM_DEBUG("Upload success, updating status\n");
        
        // 快速更新状态（持锁 < 10ms）
        if (!file_clock()) {
            return ;
        }
        
        if(s_log_fd >= 0) {
            log_db_fclose();
        }
        
        s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB);
        if(s_log_fd >= 0) {
            item.log.upload_flag = FDB_TSL_DELETED;
            um_fs_seek(s_log_fd, item.offset, SEEK_SET);
            int write_size = um_fs_write(s_log_fd, &item.log, sizeof(db_event_log_t));
            if(write_size < 1) {
                UM_DEBUG("Failed to write upload status\n");
            }
            log_db_fclose();
        } else {
            UM_DEBUG("Failed to open file for status update\n");
            // 文件打开失败，下次会重新上传（幂等）
        }
        
        file_unclock();
        
        osDelay(500);
    }
}

void event_log_system_init(void) {
    log_upload_queue_init();
    
    osThreadAttr_t upload_task_attr = {
        .name = "LogUpload",
        .priority = osPriorityNormal,
        .stack_size = 4096
    };
    osThreadNew(log_upload_task, NULL, &upload_task_attr);
    
    UM_DEBUG("Log upload system initialized (single mode with fixes)\n");
}
#endif
#if 0 //多条记录入对、出队及上传
// event_log_batch.c
static log_upload_queue_t s_upload_queue = {0};
static osSemaphoreId_t s_upload_sem = NULL;  // 信号量通知上传任务

void log_upload_queue_init(void) {
    memset(&s_upload_queue, 0, sizeof(s_upload_queue));
    s_upload_queue.mutex = osMutexNew(NULL);
    s_upload_sem = osSemaphoreNew(10, 0, NULL);  // 最大计数10，初始0
    
    if(s_upload_queue.mutex == NULL || s_upload_sem == NULL) {
        UM_DEBUG("Failed to create queue sync objects\n");
    }
}

bool log_upload_queue_push(db_event_log_t *log, uint32_t offset) {
    if(log == NULL) return false;
    
    osMutexAcquire(s_upload_queue.mutex, osWaitForever);
    
    if(s_upload_queue.count >= MAX_LOG_UPLOAD_QUEUE) {
        UM_DEBUG("Upload queue full! Dropping oldest log\n");
        // 队列满，丢弃最旧的（移动head）
        s_upload_queue.head = (s_upload_queue.head + 1) % MAX_LOG_UPLOAD_QUEUE;
        s_upload_queue.count--;
    }
    
    uint8_t idx = s_upload_queue.tail;
    memcpy(&s_upload_queue.items[idx].log, log, sizeof(db_event_log_t));
    s_upload_queue.items[idx].offset = offset;
    s_upload_queue.items[idx].valid = true;
    s_upload_queue.items[idx].enqueue_time = osKernelGetTickCount();
    
    s_upload_queue.tail = (s_upload_queue.tail + 1) % MAX_LOG_UPLOAD_QUEUE;
    s_upload_queue.count++;
    
    UM_DEBUG("Log pushed to queue, count=%d\n", s_upload_queue.count);
    osMutexRelease(s_upload_queue.mutex);
    
    // 通知上传任务有新数据
    osSemaphoreRelease(s_upload_sem);
    return true;
}

bool log_upload_queue_pop(log_upload_item_t *item) {
    if(item == NULL) return false;
    
    osMutexAcquire(s_upload_queue.mutex, osWaitForever);
    
    if(s_upload_queue.count == 0) {
        osMutexRelease(s_upload_queue.mutex);
        return false;
    }
    
    uint8_t idx = s_upload_queue.head;
    memcpy(item, &s_upload_queue.items[idx], sizeof(log_upload_item_t));
    s_upload_queue.items[idx].valid = false;
    
    s_upload_queue.head = (s_upload_queue.head + 1) % MAX_LOG_UPLOAD_QUEUE;
    s_upload_queue.count--;
    
    osMutexRelease(s_upload_queue.mutex);
    return true;
}

// 批量弹出（最多max_count条）
uint8_t log_upload_queue_pop_batch(log_upload_item_t *items, uint8_t max_count) {
    if(items == NULL || max_count == 0) return 0;
    
    osMutexAcquire(s_upload_queue.mutex, osWaitForever);
    
    uint8_t pop_count = 0;
    while(pop_count < max_count && s_upload_queue.count > 0) {
        uint8_t idx = s_upload_queue.head;
        memcpy(&items[pop_count], &s_upload_queue.items[idx], sizeof(log_upload_item_t));
        s_upload_queue.items[idx].valid = false;
        
        s_upload_queue.head = (s_upload_queue.head + 1) % MAX_LOG_UPLOAD_QUEUE;
        s_upload_queue.count--;
        pop_count++;
    }
    
    UM_DEBUG("Batch pop %d logs from queue, remain=%d\n", pop_count, s_upload_queue.count);
    osMutexRelease(s_upload_queue.mutex);
    return pop_count;
}

// 批量推回（上传失败时重新入队）
void log_upload_queue_push_batch(log_upload_item_t *items, uint8_t count) {
    if(items == NULL || count == 0) return;
    
    osMutexAcquire(s_upload_queue.mutex, osWaitForever);
    
    for(uint8_t i = 0; i < count; i++) {
        if(s_upload_queue.count >= MAX_LOG_UPLOAD_QUEUE) {
            break;  // 队列满，丢弃剩余
        }
        
        uint8_t idx = s_upload_queue.tail;
        // 从head往前插入（保持顺序）
        uint8_t insert_idx = (s_upload_queue.head + i) % MAX_LOG_UPLOAD_QUEUE;
        memcpy(&s_upload_queue.items[insert_idx], &items[i], sizeof(log_upload_item_t));
        s_upload_queue.items[insert_idx].valid = true;
        
        s_upload_queue.tail = (s_upload_queue.tail + 1) % MAX_LOG_UPLOAD_QUEUE;
        s_upload_queue.count++;
    }
    
    osMutexRelease(s_upload_queue.mutex);
}

void comm_get_once_log_batch(void) {
    if(g_status->g_mqtt_state == 0) {
        UM_DEBUG("comm_get_once_log_batch---->MQTT not connected L---%u\r\n",__LINE__);
        return;
    }
    
    db_event_log_t logs[BATCH_SIZE];
    uint32_t offsets[BATCH_SIZE];
    uint8_t read_count = 0;
    
    // === 第一阶段：批量读取日志（持锁 < 50ms）===
    if (!file_clock()) {
        return ;
    }
    
    if(s_log_fd >= 0) {
        log_db_fclose();
    }
    
    s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_RB);
    if(s_log_fd < 0) {
        UM_DEBUG("%s---- open file log.db error! L---%d\r\n",__func__,__LINE__);
        file_unclock();
        return;
    }
    
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_log_fd, sizeof(db_table_t), SEEK_SET);
    #else
        um_fs_seek(s_log_fd, 0, SEEK_SET);
    #endif
    
    // 循环读取最多BATCH_SIZE条
    for(uint8_t i = 0; i < BATCH_SIZE; i++) {
        db_event_log_t log;
        uint32_t offset;
        
        if(comm_unuploaded_event_log_read(FDB_TSL_WRITE, true, s_log_fd, &log, &offset)) {
            memcpy(&logs[read_count], &log, sizeof(db_event_log_t));
            offsets[read_count] = offset;
            read_count++;
        } else {
            break;  // 没有更多未上传日志
        }
    }
    
    log_db_fclose();
   file_unclock();  // ← 尽快释放锁
    
    if(read_count == 0) {
        g_status->g_upload_log_flag = 0;
        return;
    }
    
    UM_DEBUG("Batch read %d logs from file\n", read_count);
    
    // === 第二阶段：批量加入队列（无锁）===
    uint8_t queued_count = 0;
    for(uint8_t i = 0; i < read_count; i++) {
        if(log_upload_queue_push(&logs[i], offsets[i])) {
            queued_count++;
        } else {
            UM_DEBUG("Failed to push log %d to queue\n", i);
        }
    }
    
    UM_DEBUG("Batch queued %d/%d logs\n", queued_count, read_count);
}

// 批量上传JSON组装
static char* create_batch_upload_json(log_upload_item_t *items, uint8_t count) {
    cJSON* root_obj = cJSON_CreateObject();
    cJSON_AddStringToObject(root_obj, "SN", (char*)g_syscfg.SerialNumber);
    cJSON_AddStringToObject(root_obj, "resource","events");
    cJSON *pArray = cJSON_CreateArray();
    cJSON_AddItemToObject(root_obj, "data", pArray);
    
    for(uint8_t i = 0; i < count; i++) {
        cJSON *pArray_relay = cJSON_CreateObject();
        cJSON_AddItemToArray(pArray, pArray_relay);
        
        char cardno_number[20] = {0};
        char userid_string[20] = {0};
        char time_string[32] = {0};
        
        sprintf(cardno_number,"%u",items[i].log.card_no);
        sprintf(userid_string,"%u",items[i].log.user_id);
        
        time_t ts = items[i].log.time;
        struct tm *t1 = localtime(&ts);
        time_tm_to_string(time_string, sizeof(time_string), t1);
        
        cJSON_AddStringToObject(pArray_relay,"userID", userid_string);
        cJSON_AddStringToObject(pArray_relay,"number", cardno_number);
        cJSON_AddNumberToObject(pArray_relay, "verified", 200);
        cJSON_AddNumberToObject(pArray_relay, "doorID", 1);
        cJSON_AddNumberToObject(pArray_relay, "type", items[i].log.event_type);
        cJSON_AddNumberToObject(pArray_relay, "direction", 2);
        cJSON_AddStringToObject(pArray_relay, "time", time_string);
        cJSON_AddNumberToObject(pArray_relay, "index", items[i].log.log_id);
    }
    
    char *json_str = cJSON_PrintUnformatted(root_obj);
    cJSON_Delete(root_obj);
    return json_str;
}

void log_upload_task_batch(void *argument) {
    unused(argument);
    log_upload_item_t batch_items[BATCH_SIZE];
    uint8_t batch_count;
    
    while(1) {
        // 等待数据或超时（2秒）
        osStatus_t sem_status = osSemaphoreAcquire(s_upload_sem, 2000);
        
        if(g_status->g_mqtt_state == 0 || g_status->g_upload_log_flag == 0) {
            osDelay(1000);
            continue;
        }
        
        // 收集一批日志（最多BATCH_SIZE条，或等待2秒）
        batch_count = 0;
        uint32_t start_tick = osKernelGetTickCount();
        
        do {
            // 尝试批量弹出
            uint8_t popped = log_upload_queue_pop_batch(
                &batch_items[batch_count], 
                BATCH_SIZE - batch_count
            );
            batch_count += popped;
            
            if(batch_count >= BATCH_SIZE) {
                break;  // 已收集足够
            }
            
            // 等待更多数据（最多2秒）
            if(osSemaphoreAcquire(s_upload_sem, 100) == osOK) {
                continue;  // 有新数据，继续收集
            }
            
        } while(osKernelGetTickCount() - start_tick < 2000 && batch_count < BATCH_SIZE);
        
        if(batch_count == 0) {
            continue;
        }
        
        UM_DEBUG("Collected batch of %d logs for upload\n", batch_count);
        
        // === 第三阶段：批量上传（无锁，可能耗时数秒）===
        char *sendData = create_batch_upload_json(batch_items, batch_count);
        if(sendData == NULL) {
            UM_DEBUG("Failed to create batch JSON\n");
            log_upload_queue_push_batch(batch_items, batch_count);  // 重新入队
            continue;
        }
        
        UM_DEBUG("Uploading batch JSON: %s\n", sendData);
        
        int upload_ret = -1;
        #if(MQTT)
            upload_ret = mqtt_data_publish(sendData, strlen(sendData));
        #endif
        
        cJSON_free(sendData);
        
        if(upload_ret != 0) {
            UM_DEBUG("Failed to upload batch, will retry\n");
            log_upload_queue_push_batch(batch_items, batch_count);  // 重新入队
            osDelay(2000);  // 失败时多等待
            continue;
        }
        
        UM_DEBUG("Batch upload success (%d logs), updating status\n", batch_count);
        
        // === 第四阶段：批量更新状态（持锁 < 50ms）===
        if (!file_clock()) {
            return ERROR_DB;
        }
        
        if(s_log_fd >= 0) {
            log_db_fclose();
        }
        
        s_log_fd = um_fs_open(DEFAULT_LOG_WR_FILENAME, UM_FS_WRB);
        if(s_log_fd >= 0) {
            uint8_t updated_count = 0;
            
            for(uint8_t i = 0; i < batch_count; i++) {
                batch_items[i].log.upload_flag = FDB_TSL_DELETED;
                um_fs_seek(s_log_fd, batch_items[i].offset, SEEK_SET);
                int write_size = um_fs_write(s_log_fd, &batch_items[i].log, sizeof(db_event_log_t));
                
                if(write_size > 0) {
                    updated_count++;
                } else {
                    UM_DEBUG("Failed to update log %d status\n", i);
                }
            }
            
            UM_DEBUG("Updated %d/%d log statuses\n", updated_count, batch_count);
            log_db_fclose();
        } else {
            UM_DEBUG("Failed to open file for status update\n");
        }
        
        file_unclock();  // ← 释放锁
        
        // 批量上传后稍作延迟
        osDelay(500);
    }
}

void log_upload_system_init(void) {
    // 初始化队列
    log_upload_queue_init();
    
    // 创建批量上传任务
    osThreadAttr_t upload_task_attr = {
        .name = "LogUploadBatch",
        .priority = osPriorityNormal,
        .stack_size = 4096
    };
    osThreadNew(log_upload_task_batch, NULL, &upload_task_attr);
    
    UM_DEBUG("Log upload system initialized (batch mode)\n");
}


#endif

#endif


#endif
int upload_event_log(uint32_t cardno,uint32_t uid,uint8_t verified,uint8_t door_id,uint8_t EventType,struct tm *time, uint32_t index)
{
    int ret = -1;
    char time_string[32] = "2026-03-23 19:08:30";
    // struct tm time;
    char *sendData;
    char cardno_number[20] = { 0 };
    char userid_string[20] = {0};
    #if(enabled_4G)
        uint8_t count = 0;
        BaseType_t xReturn;
    #endif
    sprintf(cardno_number,"%u",cardno);
    sprintf(userid_string,"%u",uid);
    // rtc_get_time_pcf8563(&time);
    time_tm_to_string(time_string, sizeof(time_string), time);
    #if (DEBUG)
    UM_DEBUG("upload_event_log  time_string:%s,time->tm_hour:%d, [L]------%u\r\n",time_string,time->tm_hour,__LINE__);
    #endif
    cJSON* root_obj = cJSON_CreateObject();
    cJSON_AddStringToObject(root_obj, "SN", (char*)g_syscfg.SerialNumber/*ClientID*/);
    cJSON_AddStringToObject(root_obj, "resource","events");
    cJSON *pArray = cJSON_CreateArray();          // 创建数组类型结构体
    cJSON_AddItemToObject(root_obj, "data", pArray); // 添加数组到根部结构体
    
    cJSON *pArray_relay = cJSON_CreateObject(); // 创建JSON子叶结构体
    cJSON_AddItemToArray(pArray, pArray_relay); // 添加子叶结构体到数组结构体
    // cJSON_AddNumberToObject(pArray_relay, "userID", uid); // 添加整型数据到子叶结构体
    cJSON_AddStringToObject(pArray_relay,"userID", userid_string);
    // cJSON_AddStringToObject(pArray_relay,"cardNo", cardno_number);
    cJSON_AddStringToObject(pArray_relay,"number", cardno_number);
    
    cJSON_AddNumberToObject(pArray_relay, "verified", verified); // 添加整型数据到子叶结构体
    cJSON_AddNumberToObject(pArray_relay, "doorID", door_id); // 添加整型数据到子叶结构体
    cJSON_AddNumberToObject(pArray_relay, "type", EventType); // 添加整型数据到子叶结构体
    cJSON_AddNumberToObject(pArray_relay, "direction", 2); // 添加整型数据到子叶结构体
    cJSON_AddStringToObject(pArray_relay, "time", time_string); // 添加字符串类型数据到子叶结构体
    cJSON_AddNumberToObject(pArray_relay, "index", index); // 添加整型数据到根部结构体
    if(EventType == EVENT_NETWORK_DISCONNECT)
    {
        cJSON_AddNumberToObject(pArray_relay, "reason", cardno); // 添加整型数据到子叶结构体
    }

    sendData = cJSON_PrintUnformatted(root_obj); // 从cJSON对象中获取有格式的JSON对象
    #if (DEBUG)
    UM_DEBUG("upload_event_log----->sendData:%s\n", sendData);
    #endif
    char copy_data[400] = {0};
    memcpy(copy_data, sendData, strlen(sendData));
    if(sendData)
        cJSON_free((void *)sendData);
    if(root_obj)
        cJSON_Delete(root_obj);

    #if(DEVICE_TYPE == DEV_MCHINE)
        #if(MQTT)
            ret = mqtt_data_publish(copy_data, strlen(copy_data));
        #endif
    #elif(DEVICE_TYPE == DEV_CONTROLER)
        #if(MQTT)
            ret = mqtt_data_publish(copy_data, strlen(copy_data));
        #endif
    #endif
    UM_DEBUG("%s-------> ret is %d\r\n", __func__, ret);
    // cJSON_Delete(pArray_relay);
    return ret;
}
#if (ENBALE_EVENT_LOG)
bool fdb_event_log_append(uint8_t event, uint32_t cardno, uint64_t uid/*, cache_log_t *cachebuf*/)
{
    static uint32_t index = 0;
    index++;
    #if (RTC)
	struct tm event_time;
	rtc_get_time_pcf8563(&event_time);
    #else
    um_rtc_get_timezone();
	#endif
    upload_event_log(cardno, uid,200,1,event,&event_time, index);

    return true;
}
#endif
#if ((KEY != KEY_NONE) && (CLOUD_PASSWORD)) || (CLOUD_CARDNO)
/**************************************************************************************
* FunctionName   : upload_Online_password()
* Description    : 在线验证密码或者卡号
* EntryParameter :  
                   key_number:密码或卡号
                   resource：0 密码， 1 卡号
                   cardType
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
int upload_Online_password(uint8_t* key_number, uint8_t resource, uint8_t cardType)
{
    char time_string[32] = "2026-03-23 19:08:30";
    char *sendData;
    #if(enabled_4G)
    BaseType_t xReturn;
    #endif
    #if (RTC)
    struct tm time;
    rtc_get_time_pcf8563(&time);
    time_tm_to_string(time_string, sizeof(time_string), &time);
    #endif
    #if (KEY_DEBUG)
    UM_DEBUG("key_number:%s\n", key_number);
    #endif
    cJSON* root_obj = cJSON_CreateObject();
    cJSON_AddStringToObject(root_obj, "SN", (char*)g_syscfg.SerialNumber/*ClientID*/);
    cJSON_AddStringToObject(root_obj, "operation","SEARCH");
    if(resource == TYPE_CARDNO)
    {
       cJSON_AddStringToObject(root_obj, "resource","cardno"); 
       cJSON_AddNumberToObject(root_obj, "type", cardType);
    }
    else
        cJSON_AddStringToObject(root_obj, "resource","password");
    cJSON_AddStringToObject(root_obj, "serial","205074");
    cJSON *pArray = cJSON_CreateObject();          // 创建数组类型结构体
    cJSON_AddItemToObject(root_obj, "data", pArray); // 添加数组到根部结构体
    
    // cJSON *pArray_relay = cJSON_CreateObject(); // 创建JSON子叶结构体
    // cJSON_AddItemToArray(pArray, pArray_relay); // 添加子叶结构体到数组结构体
    cJSON_AddStringToObject(pArray, "value", (char*)key_number); // 添加字符串数据到子叶结构体
    cJSON_AddStringToObject(pArray, "time", time_string); // 添加字符串类型数据到根部结构体
    sendData = cJSON_PrintUnformatted(root_obj); // 从cJSON对象中获取有格式的JSON对象
    #if (DEBUG)
    UM_DEBUG("upload_Online_password----->sendData:%s\n", sendData);
    #endif
    char copy_data[400] = { 0 };
    memcpy(copy_data, sendData, strlen(sendData));
    if(sendData)
        cJSON_free((void *)sendData);
    if(root_obj)
        cJSON_Delete(root_obj);
    #if(DEVICE_TYPE == DEV_MCHINE)  
        #if(MQTT)   
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
        #endif
    #elif(DEVICE_TYPE == DEV_CONTROLER)
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    #endif
    return 0;
}
#endif

