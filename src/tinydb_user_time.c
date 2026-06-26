/*
 * ****************************************************************
 * Copyright(c) 2019-2030 thinmoo.tec
 * All rights reserved
 * File    :   tinydb_user.c
 * Time    :   2025/05/24 17:50:55
 * Author  :   
 * Version :   1.0
 * Contact :   
 * ****************************************************************
 */

#include "tinydb_user.h"
#include "db.h"
#include "device_config.h"
#include "tinysyscfg.h"
#include "user.h"
#include "event_log.h"
#include "file_clock.h"
#include "pcf8563.h"

#include "time.h"

#include "um_log.h"
#include "um_sys.h"
#include "um_os.h"
#include "um_rtc.h"
#include "cJSON.h"
#include "um_file.h"


#if (USER_TIME_DB_ENABLE)
    #if (ENABLE_SPIFFS_TABLE)
        #define DEFAULT_USERTIMEDB_FILENAME "/spiffs/user_time.db"
    #elif (ENABLE_LITTLEFS_TABLE)
        #define DEFAULT_USERTIMEDB_FILENAME "/littlefs/user_time.db"
    #endif
static int s_usertimefile = -1;
// extern uint32_t g_user_time_count;

static void s_usertimefile_close(void)
{
    um_fs_close(s_usertimefile);
    s_usertimefile =  -1; 
    return;
}

cache_buf_t *user_times;
db_user_time_t *user_time_buf;

/**************************************************************************************
* FunctionName   : db_find_user_time_bytpdid()
* Description    : 循环遍历查找user_times中相应的tpgid，并返回user_time数据
* EntryParameter : id:tpgid, user_time:返回查找到的user_time_data, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:查找成功、非0:查找失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
int32_t db_find_user_time_bytpdid(uint8_t id, db_user_time_t *user_time, cache_buf_t *cachebuf, int filefd)
{
    unused(cachebuf);
    int ret_status = -1;
    if(!id)
        return 1;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (NULL == user_time || 0 > filefd)
            {
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
                break;
            }
            if (id < 1)
            {
                UM_DEBUG("%s-----id number is NULL.  L----%d\r\n", __func__,__LINE__);
                ret_status = -1;
                break;
            }
        }
#else
        if (NULL == user_time || filefd == NULL)
        {
            #if (DEBUG)
                UM_DEBUG("Param error\r\n");
            #else
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
            #endif
            break;
        }
        if (id < 1)
        {
            #if (DEBUG)
                UM_DEBUG("id number input error\r\n");
            #else
                UM_DEBUG("%s-----id number input error.  L----%d\r\n", __func__,__LINE__);
            #endif
            ret_status = -1;
            break;
        }
#endif

#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
#if (FILE_WR_TIME)
        double runTime = 0;
        struct timeval timeStart1, timeEnd1, timeStart2, timeEnd2, timeStart3, timeEnd3;
        gettimeofday(&timeStart1, NULL);
#endif
        for (int i = 0; i < USER_TIMES_MAX; i++)
        {
            #if (DEBUG)
                UM_DEBUG("db_find_user_time_bytpdid id %d\r\n", id);
            #endif
            int readSize = um_fs_read(filefd, user_time, sizeof(db_user_time_t));
            if(readSize < 1)
            {
                UM_DEBUG("%s-----fread users.db end.i is %d. L-----%d\r\n",__func__,i,__LINE__);
                break;
            }
            if (user_time->TpgID == id)
            {
                #if (DEBUG)
                    UM_DEBUG("i is %d, id is %u \r\n", i, id);
                    UM_DEBUG("offset is %d\n", offset);
                #endif
                ret_status = 0;
                break;
            }
        }
        if (ret_status < 0) //未找到时间策略
        {
            #if (DEBUG)
                UM_DEBUG("db_find_user_time_bytpdid find fail \r\n");
            #endif
            return ret_status;
        }
#if (FILE_WR_TIME)
        gettimeofday(&timeEnd1, NULL);
        runTime = (timeEnd1.tv_sec - timeStart1.tv_sec) + (double)(timeEnd1.tv_usec - timeStart1.tv_usec) / 1000000;
#if (DEBUG)
        UM_DEBUG("search runTime is %lf s\n\n", runTime);
        UM_DEBUG("ftell(s_user_fd) is %ld\n", ftell(filefd));
#endif
        // 跳转到指定偏移位置读数据
        gettimeofday(&timeStart2, NULL);
#endif

#if (FILE_WR_TIME)
        gettimeofday(&timeEnd2, NULL);
        runTime = (timeEnd2.tv_sec - timeStart2.tv_sec) + (double)(timeEnd2.tv_usec - timeStart2.tv_usec) / 1000000;
#endif
#if (FILE_WR_TIME)
        gettimeofday(&timeStart3, NULL);
#endif
#else
        db_query_t sh;
        if (tinydb_query_init(&sh, filefd))
        {
#if (DEBUG)
            UM_DEBUG("filefd  error\r\n");
#endif
            ret_status = -1;
        }
        db_user_t tmp_user;
        sh.bufferlen = sizeof(db_user_t);
        sh.buffer = (uint8_t *)&tmp_user;

        while (!tinydb_read_loop(&sh))
        {
            //UM_DEBUG("tmp_user.user_id is %d\n", tmp_user.user_id);
            if ((sh.datalen > 0) && id == tmp_user.user_id)
            {
                memcpy(user, sh.buffer, sizeof(db_user_t));
                ret_status = 0;
                // UM_DEBUG("找到了\n");
                break;
            }
        }
#endif
    } while (0);

    return ret_status;
}
#else
int32_t db_find_user_time_bytpdid(uint8_t id, db_user_time_t *user_time, cache_buf_t *cachebuf, int filefd)
{
    int ret_status = -1;
    if(!id)
        return 1;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (NULL == cachebuf || 0 > filefd)
            {
                #if (DEBUG)
                    UM_DEBUG("%s-----Param error.L----%d\r\n",__func__,__LINE__);
                #else
                    UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
                #endif
                break;
            }
            if (id < 1)
            {
                #if (DEBUG)
                    UM_DEBUG("%s-----id number is NULL.  L----%d\r\n",  __func__,__LINE__);
                #else
                    UM_DEBUG("%s-----id number is NULL.  L----%d\r\n", __func__,__LINE__);
                #endif
                ret_status = -1;
                break;
            }
        }
#else
        if (NULL == user_time || filefd == NULL)
        {
            #if (DEBUG)
                UM_DEBUG("Param error\r\n");
            #else
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
            #endif
            break;
        }
        if (id < 1)
        {
            #if (DEBUG)
                UM_DEBUG("id number input error\r\n");
            #else
                UM_DEBUG("%s-----id number input error.  L----%d\r\n", __func__,__LINE__);
            #endif
            ret_status = -1;
            break;
        }
#endif

#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
#if (FILE_WR_TIME)
        double runTime = 0;
        struct timeval timeStart1, timeEnd1, timeStart2, timeEnd2, timeStart3, timeEnd3;
        gettimeofday(&timeStart1, NULL);
#endif
        uint32_t offset = 0;
        for (int i = 0; i < USER_TIMES_MAX; i++)
        {
            #if (DEBUG)
                UM_DEBUG("db_find_user_time_bytpdid cachebuf[i].m_pair.m_key %u \r\n",cachebuf[i].m_pair.m_key);
                UM_DEBUG("db_find_user_time_bytpdid id %d\r\n", id);
            #endif
            if (cachebuf[i].m_pair.m_key == id)
            {
                offset = cachebuf[i].m_pair.m_offset;
                #if (DEBUG)
                    UM_DEBUG("i is %d, id is %u \r\n", i, id);
                    UM_DEBUG("offset is %d\n", offset);
                #endif
                ret_status = 0;
                break;
            }
        }
        if (ret_status < 0) //未找到时间策略
        {
            #if (DEBUG)
                UM_DEBUG("db_find_user_time_bytpdid find fail \r\n");
            #endif
            return ret_status;
        }
#if (FILE_WR_TIME)
        gettimeofday(&timeEnd1, NULL);
        runTime = (timeEnd1.tv_sec - timeStart1.tv_sec) + (double)(timeEnd1.tv_usec - timeStart1.tv_usec) / 1000000;
#if (DEBUG)
        UM_DEBUG("search runTime is %lf s\n\n", runTime);
        UM_DEBUG("ftell(s_user_fd) is %ld\n", ftell(filefd));
#endif
        // 跳转到指定偏移位置读数据
        gettimeofday(&timeStart2, NULL);
#endif
        um_fs_seek(filefd, offset, SEEK_SET);
#if (FILE_WR_TIME)
        gettimeofday(&timeEnd2, NULL);
        runTime = (timeEnd2.tv_sec - timeStart2.tv_sec) + (double)(timeEnd2.tv_usec - timeStart2.tv_usec) / 1000000;
#if (DEBUG)
        UM_DEBUG("um_fs_seek runTime is %lf s\n\n", runTime);
#endif
#endif
/*
        gettimeofday(&timeStart2, NULL);

        um_fs_seek(filefd, 0, SEEK_END);//跳转到流末尾

        gettimeofday(&timeEnd2, NULL);

        runTime = (timeEnd2.tv_sec - timeStart2.tv_sec) + (double)(timeEnd2.tv_usec - timeStart2.tv_usec) / 1000000;
        #if (DEBUG)
        printf("SEEK_END runTime is %lf s\n\n", runTime);
        #endif
*/
#if (FILE_WR_TIME)
        gettimeofday(&timeStart3, NULL);
#endif
        int readSize = um_fs_read(filefd, user_time, sizeof(db_user_time_t));
#if (FILE_WR_TIME)
        gettimeofday(&timeEnd3, NULL);

        runTime = (timeEnd3.tv_sec - timeStart3.tv_sec) + (double)(timeEnd3.tv_usec - timeStart3.tv_usec) / 1000000;
#if (DEBUG)
        UM_DEBUG("read runTime is %lf s\n\n", runTime);
#endif
#endif
        if (readSize < 1)
        {
            UM_DEBUG("%s-----readSize: %d.  L----%d\r\n", __func__,readSize,__LINE__);
            UM_DEBUG("%s-----fread user_time.db failed.  L----%d\r\n", __func__,__LINE__); 
            ret_status = -1;
        }
#else
        db_query_t sh;
        if (tinydb_query_init(&sh, filefd))
        {
#if (DEBUG)
            UM_DEBUG("filefd  error\r\n");
#endif
            ret_status = -1;
        }
        db_user_t tmp_user;
        sh.bufferlen = sizeof(db_user_t);
        sh.buffer = (uint8_t *)&tmp_user;

        while (!tinydb_read_loop(&sh))
        {
            //UM_DEBUG("tmp_user.user_id is %d\n", tmp_user.user_id);
            if ((sh.datalen > 0) && id == tmp_user.user_id)
            {
                memcpy(user, sh.buffer, sizeof(db_user_t));
                ret_status = 0;
                // UM_DEBUG("找到了\n");
                break;
            }
        }
#endif
    } while (0);

    return ret_status;
}
#endif
/**************************************************************************************
* FunctionName   : db_find_user_time()
* Description    : 查找user_times中与参数id相对应的user_time，并返回数量
* EntryParameter : id:TpgID, user: user_time, cachebuf:用户表索引user_times
* ReturnValue    : count:查找到策略表个数
**************************************************************************************/
uint8_t db_find_user_time(uint8_t *id, db_user_time_t *user_time, cache_buf_t *cachebuf)
{
    int32_t ret = ERROR_DB;
    uint8_t count = 0;
    #if (DEBUG)
    int errNum = 0;
    #endif
    if (!file_clock()) {
        return ERROR_DB;
    }
    if(s_usertimefile > 0)
    {
        UM_DEBUG("s_usertimefile is not null! L---%u\r\n",__LINE__);
        s_usertimefile_close();
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_RB);
    if (s_usertimefile < 0)
    {
        #if (DEBUG)
        errNum = errno;
        UM_DEBUG("%s---- errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return 0;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usertimefile, sizeof(db_table_t), SEEK_SET);
#endif
    for (int i = 0; i < USER_TIMES_MAX; i++)
    {
        #if (DEBUG)
        UM_DEBUG("db_find_user_time- > id[%d] :%d\r\n", i, id[i]);
        #endif
        ret = db_find_user_time_bytpdid(id[i], &user_time[count], cachebuf, s_usertimefile);
        if (ret == 0)
        {
            count++;
        }
    }
    s_usertimefile_close();
    file_unclock();
    return count;
}
/**************************************************************************************
* FunctionName   : db_find_all_user_time()
* Description    : 查找user_times中应用于所有人的user_time，并返回数量
* EntryParameter : user_time: 时间策略user_time, cachebuf:用户表时间策略表索引user_times
* ReturnValue    : 时间策略表的数量
**************************************************************************************/
int db_find_all_user_time(db_user_time_t *user_time, cache_buf_t *cachebuf)
{
    // int32_t ret = ERROR_DB;
    // uint32_t id = 0;
    int count = 0;
    #if (ENABLE_FILES_NOCACHE)
    unused(cachebuf);
    if(user_time == NULL)
    #else
    if(user_time == NULL || cachebuf == NULL)
    #endif
    {
        UM_DEBUG("db_find_all_user_time---> Param error. L---%u\r\n",__LINE__);
        return 0;
    }
    db_user_time_t s_user_time;
    // int errNum = 0; 
    if (!file_clock()) {
        return 0;
    }  
    if(s_usertimefile > 0)
    {
        UM_DEBUG("s_usertimefile is not null! L---%u\r\n",__LINE__);
        s_usertimefile_close();
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_RB);
    if (s_usertimefile < 0)
    {
        #if (DEBUG)
        errNum = errno;
        UM_DEBUG("%s----- errNum:%d, reason:%s [L]---%u\r\n",__func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return 0;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usertimefile, sizeof(db_table_t), SEEK_SET);
#endif
    for (int i = 0; i < USER_TIMES_MAX; i++)
    {
        int readSize = um_fs_read(s_usertimefile, &s_user_time, sizeof(db_user_time_t));
        if (readSize < 1) //
        {
            #if (DEBUG)
                int ret = feof(s_usertimefile);
                UM_DEBUG("db_find_all_user_time()---> feof():i is %d   ret is %d\r\n", i, ret); //ret 为非0值，则表示文件结束
            #endif
            break;
        }
        if(s_user_time.TpgID == 0)
        {
            continue;
        }
        #if(Time_Group_DEBUG)
            UM_DEBUG("\r\ndb_find_all_user_time()\r\n");
            UM_DEBUG("s_user_time[%d].TpgID:%u\n", i,s_user_time.TpgID);
            UM_DEBUG("s_user_time[%d].PassageMode:%u\n", i,s_user_time.PassageMode);
            UM_DEBUG("s_user_time[%d].StartDate:%u\n", i,s_user_time.StartDate);
            UM_DEBUG("s_user_time[%d].EndDate:%u\n", i,s_user_time.EndDate);
            UM_DEBUG("s_user_time[%d].StartTime1:%u\n", i,s_user_time.StartTime1);
            UM_DEBUG("s_user_time[%d].EndTime1:%u\n", i,s_user_time.EndTime1);
            UM_DEBUG("s_user_time[%d].StartTime2:%u\n", i,s_user_time.StartTime2);
            UM_DEBUG("s_user_time[%d].EndTime2:%u\n", i,s_user_time.EndTime2);
            UM_DEBUG("s_user_time[%d].StartTime3:%u\n", i,s_user_time.StartTime3);
            UM_DEBUG("s_user_time[%d].EndTime3:%u\n", i,s_user_time.EndTime3);
            UM_DEBUG("s_user_time[%d].TimeMode:%d\r\n", i,s_user_time.TimeMode);
            UM_DEBUG("s_user_time[%d].ApplyAllUsers:%d\r\n", i,s_user_time.ApplyAllUsers);
            UM_DEBUG("\r\n");
        #endif
        if ((s_user_time.ApplyAllUsers) && (s_user_time.TpgID != 0)) 
        {
            memcpy(&user_time[count], &s_user_time, sizeof(db_user_time_t));
            count++;
        }
        memset(&s_user_time, 0, sizeof(db_user_time_t));
    }
    #if (Time_Group_DEBUG)
    UM_DEBUG("\r\ndb_find_all_user_time().count:%d\r\n", count);
    #endif
    s_usertimefile_close();
    file_unclock();
    return count;
}

/**************************************************************************************
* FunctionName   : db_user_time_serial()
* Description    : 循环遍历新增/删除user_time_data至user_times中，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:tpgid, user_time:时间策略表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE) 
static COMM_RET db_user_time_serial(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(netorder);
    unused(id);
    unused(cachebuf);
    COMM_RET ret_status = ERROR_DB;
    bool modify = false;
    db_user_time_t user_time;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (0 > filefd || NULL == user_time_data || (size < 1))
            {
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
                break;
            }
        }
#else
        if (NULL == user_time_data || filefd < 0)
        {
            UM_DEBUG("Param error\r\n");
            break;
        }
        if (id < 1)
        {
            UM_DEBUG("id number input error\r\n");
            ret_status = ERROR_DB;
            break;
        }
#endif
        for (uint8_t loop = 0; loop < (size); loop++)
        {
        #if 0
            if (add)
            {
                #if (ENABLE_CACHE_COUNT)
                if(g_status->user_time_count >= USER_TIMES_MAX)
                #else
                if (db_dev_info_get()->user_time_count >= USER_TIMES_MAX)
                #endif
                {
                    #if(Multiple_Single_Time_ENBLE)
                        ret_status = ERROR_MAX_COUNT;
                        break;
                    #else
                        #if (ENABLE_CACHE_COUNT)
                        g_status->user_time_count = 1;
                        #else
                        db_dev_info_get()->user_time_count = 1;
                        #endif
                    #endif
                }
            }
            else
        #else
            if(!add)
        #endif
            {
                #if (ENABLE_CACHE_COUNT)
                if(0 >= g_status->user_time_count)
                #else
                if (0 >= db_dev_info_get()->user_time_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }          
            memcpy(&user_time, &user_time_data[loop], sizeof(db_user_time_t));
            if (add)
            {
                if ((user_time.TpgID >= TPGID_BE_VAILD) ||  (user_time.TpgID == TPGID_BE_DELETE) )
                {
                    UM_DEBUG("%s-----user_time.TpgID >= 0xff valid, L----%d\r\n", __func__,__LINE__);
                    continue;
                }
            }
            else
            {
                if ((user_time.TpgID >= TPGID_BE_VAILD) ||  (user_time.TpgID == TPGID_BE_DELETE) )
                {
                    UM_DEBUG("%s-----user_time.TpgID >= 0xff valid, L----%d\r\n", __func__,__LINE__);                
                    continue;
                }
            }            
            #if (Time_Group_DEBUG)
                UM_DEBUG("db_user_time_serial----> user_time.TpgID = %d \r\n",user_time.TpgID);
            #endif
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            uint32_t offset = 0;
            uint32_t offset_tmp = 0;
            db_user_time_t usertime_cachedata;
            for (int i = 0; i < USER_TIMES_MAX; i++)
            {
                int readSize = um_fs_read(filefd, &usertime_cachedata, sizeof(db_user_time_t));
                if(readSize < 0)
                {
                    #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("%s-----fread user.db end.i is %d.L-----%d\r\n",__func__,i,__LINE__);
                    #endif
                    offset = (um_fs_seek(filefd,0,UM_FS_SEEK_CUR)- sizeof(db_user_time_t));
                    break;
                }
                offset = (um_fs_seek(filefd,0,UM_FS_SEEK_CUR)- sizeof(db_user_time_t));
            #if (DEBUG)
                UM_DEBUG("db_user_time_serial----> offset = %d,L----%d\r\n",offset,__LINE__);
            #endif
                if(add)
                {
                    if ((usertime_cachedata.TpgID == TPGID_BE_DELETE) || (usertime_cachedata.TpgID == TPGID_BE_VAILD))
                    {
                        offset_tmp = offset;
                        #if (DEBUG)
                        UM_DEBUG("%s------i is %d.user_cachedata.user_id is null,offset_tmp:%u L------%d\r\n",__func__,i,offset_tmp,__LINE__);
                        #endif
                    }
                }
                if ((usertime_cachedata.TpgID == user_time.TpgID) && (user_time.TpgID != 0)) //已存在
                {
                    #if (Time_Group_DEBUG)
                    UM_DEBUG("user_time.TpgID ,already exists.\r\n");
                    #endif
                    if (!add)
                    {
                        um_fs_seek(filefd, offset, SEEK_SET);
                        memset(&usertime_cachedata, 0x0, sizeof(db_user_time_t));
                        int user_size = um_fs_write(filefd, &usertime_cachedata, sizeof(db_user_time_t));
                        if (user_size < 0)
                        {
                            #if (DEBUG)
                                UM_DEBUG("%s-----fwrite user_time.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            g_status->user_time_count--;
                            // db_dev_info_get()->user_time_count--;
                            ret_status = ERROR_OK;
                        }
                        modify = true;
                    }
                    else
                    {
                        #if (DEBUG)
                            UM_DEBUG("update user_times data.\r\n");
                        #endif
                        um_fs_seek(filefd, offset, SEEK_SET);
                        int user_size = um_fs_write(filefd, &usertime_cachedata, sizeof(db_user_time_t));
                        if (user_size < 0)
                        {
                            #if (TINYDB_USER_DEBUG)
                                UM_DEBUG("%s-----fwrite user_time.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            modify = true;
                            ret_status = ERROR_OK;
                        }
                        #if (Time_Group_DEBUG)
                            UM_DEBUG("already exists, update user_time data.\r\n");
                        #endif
                    }
                    break;
                }
                else
                    modify = false;                  
            }
            if (add && (!modify))
            {
                if (add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if(g_status->user_time_count >= USER_TIMES_MAX)
                    #else
                    if (db_dev_info_get()->user_time_count >= USER_TIMES_MAX)
                    #endif
                    {
                        #if(Multiple_Single_Time_ENBLE)
                            ret_status = ERROR_MAX_COUNT;
                            break;
                        #else
                            #if (ENABLE_CACHE_COUNT)
                            g_status->user_time_count = 1;
                            #else
                            db_dev_info_get()->user_time_count = 1;
                            #endif
                        #endif
                    }
                }
                if(offset_tmp >= sizeof(db_user_time_t))
                    offset = offset_tmp;
                else
                    offset += sizeof(db_user_time_t);
                #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("add a new usertimer. offset is %d.L----->%d\n", offset, __LINE__);
                #endif
                um_fs_seek(filefd, offset, SEEK_SET);
                g_status->user_time_count++;
                // db_dev_info_get()->user_time_count++;
                int user_size = um_fs_write(filefd, &user_time, sizeof(db_user_time_t));
                if (user_size < 0)
                {
                #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("%s-----fwrite user_time.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                #endif
                    ret_status = ERROR_DB;
                }
                else
                {
                    ret_status = ERROR_OK;
                }
            }
            else if (add && (modify))
            {
                ret_status = ERROR_OK;
            }
            memset(&user_time, 0x0, sizeof(db_user_time_t));
        }
#endif
    } while (0);
    return ret_status;
}
#else
static COMM_RET db_user_time_serial(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(netorder);
    unused(id);
    COMM_RET ret_status = ERROR_DB;
    bool modify = false;
    db_user_time_t user_time;
    // db_user_time_t cachebuf_user_time;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (NULL == cachebuf || 0 > filefd || NULL == user_time_data || (size < 1))
            {
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
                break;
            }
        }
#else
        if (NULL == user_time_data || filefd < 0)
        {
            UM_DEBUG("Param error\r\n");
            break;
        }
        if (id < 1)
        {
            UM_DEBUG("id number input error\r\n");
            ret_status = ERROR_DB;
            break;
        }
#endif
        for (uint8_t loop = 0; loop < (size); loop++)
        {
        #if 0
            if (add)
            {
                #if (ENABLE_CACHE_COUNT)
                if(g_status->user_time_count >= USER_TIMES_MAX)
                #else
                if (db_dev_info_get()->user_time_count >= USER_TIMES_MAX)
                #endif
                {
                    #if(Multiple_Single_Time_ENBLE)
                        ret_status = ERROR_MAX_COUNT;
                        break;
                    #else
                        #if (ENABLE_CACHE_COUNT)
                        g_status->user_time_count = 1;
                        #else
                        db_dev_info_get()->user_time_count = 1;
                        #endif
                    #endif
                }
            }
            else
        #else
            if(!add)
        #endif
            {
                #if (ENABLE_CACHE_COUNT)
                if(0 >= g_status->user_time_count)
                #else
                if (0 >= db_dev_info_get()->user_time_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }          
            memcpy(&user_time, &user_time_data[loop], sizeof(db_user_time_t));
            if (add)
            {
                if ((user_time.TpgID >= TPGID_BE_VAILD) ||  (user_time.TpgID == TPGID_BE_DELETE) )
                {
#if (DEBUG)
                    UM_DEBUG(" user_time.TpgID >= 0xff valid\n");
#else
                    UM_DEBUG("%s-----user_time.TpgID >= 0xff valid, L----%d\r\n", __func__,__LINE__);
#endif
                    continue;
                }
            }
            else
            {
                if ((user_time.TpgID >= TPGID_BE_VAILD) ||  (user_time.TpgID == TPGID_BE_DELETE) )
                {
#if (DEBUG)
                    UM_DEBUG("user_time.TpgID >= 0xff valid\n");
#else
                    UM_DEBUG("%s-----user_time.TpgID >= 0xff valid, L----%d\r\n", __func__,__LINE__);
#endif                  
                    continue;
                }
            }            
            #if (Time_Group_DEBUG)
                UM_DEBUG("db_user_time_serial----> user_time.TpgID = %d \r\n\n",user_time.TpgID);
            #endif
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            uint32_t offset = 0;
            for (int i = 0; i < USER_TIMES_MAX; i++)
            {
                #if (Time_Group_DEBUG)
                    UM_DEBUG("db_user_time_serial----> cachebuf[%d].m_pair.m_key =%u,cachebuf[%d].m_pair.m_offset:%u\r\n", i, cachebuf[i].m_pair.m_key,i,cachebuf[i].m_pair.m_offset);
                #endif
                if ((cachebuf[i].m_pair.m_key == user_time.TpgID) && (user_time.TpgID != 0)) //已存在
                {
                    #if (Time_Group_DEBUG)
                    UM_DEBUG("user_time.TpgID 已存在。\r\n");
                    #endif
                    offset = cachebuf[i].m_pair.m_offset;
                    if (!add)
                    {
                        #if (Time_Group_DEBUG)
                            UM_DEBUG("cachebuf[i].m_pair.m_key == user_time.TpgID %s:  i is %d\n", __func__, i);
                            UM_DEBUG("cachebuf[i].m_pair.m_key == user_time.TpgID %s:  offset is %d\n", __func__, offset);
                        #endif
                        memset(&cachebuf[i], 0x0, sizeof(cache_buf_t));
                        g_status->user_time_count--;
                        // db_dev_info_get()->user_time_count--;
                        modify = true;
                        ret_status = ERROR_OK;
                    }
                    else
                    {
                        // cachebuf[i].m_pair.m_key = user.user_id;
                        modify = true;
                        #if (Time_Group_DEBUG)
                            UM_DEBUG("已存在, 则update user_time data.\r\n");
                        #endif
                        ret_status = ERROR_OK;
                    }
                    break;
                }
                else
                {
                    modify = false;
                }                   
            }
            if (add && (!modify))
            {
                if (add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if(g_status->user_time_count >= USER_TIMES_MAX)
                    #else
                    if (db_dev_info_get()->user_time_count >= USER_TIMES_MAX)
                    #endif
                    {
                        #if(Multiple_Single_Time_ENBLE)
                            ret_status = ERROR_MAX_COUNT;
                            break;
                        #else
                            #if (ENABLE_CACHE_COUNT)
                            g_status->user_time_count = 1;
                            #else
                            db_dev_info_get()->user_time_count = 1;
                            #endif
                        #endif
                    }
                }
                for (int i = 0; i < USER_TIMES_MAX; i++)
                {
                    #if(Multiple_Single_Time_ENBLE)
                    if ((cachebuf[i].m_pair.m_key == TPGID_BE_DELETE) || (cachebuf[i].m_pair.m_key == TPGID_BE_VAILD))
                    #endif
                    {
                        #if (ENABLE_CHECK_TABLE_HEADER)
                        offset = (i) * sizeof(db_user_time_t) + sizeof(db_table_t); 
                        #else
                        offset = (i) * sizeof(db_user_time_t); //cachebuf[i].m_pair.m_offset;
                        #endif
                        cachebuf[i].m_pair.m_key = user_time.TpgID;
                        cachebuf[i].m_pair.m_offset = offset;
                        // cachebuf[i].m_count = i;                       
                        #if (DEBUG)
                            UM_DEBUG("%s-----> offset: %d, i=%d.L-----%d\r\n",__func__, offset,i, __LINE__);
                            UM_DEBUG("add && (!modify) %s: i  is %d,cachebuf[i].m_pair.m_key:%u\n", __func__, i,cachebuf[i].m_pair.m_key);
                            UM_DEBUG("add && (!modify) %s: i  is %d\n", __func__, i);
                            UM_DEBUG("add && (!modify) %s: offset is %d\n", __func__, offset);
                        #endif

                        // db_dev_info_get()->user_time_count++;
                        g_status->user_time_count++;
                        ret_status = ERROR_OK;
                        break;
                    }
                }
            }
            #if (Time_Group_DEBUG)
                UM_DEBUG("db_user_time_serial-----> offset  is %u.L-----%d\n", offset,__LINE__);
            #endif
            // 跳转到指定偏移位置写数据
            // if(offset > 1)
            if (ret_status == ERROR_OK)
            {        
                um_fs_seek(filefd, offset, SEEK_SET);
                // for(uint8_t loop=0;loop<(size/4);loop++)
                {
                    if (!add)
                    {
                        memset(&user_time, 0x0, sizeof(db_user_time_t));
                    }
                    int user_time_size = um_fs_write(filefd, &user_time, sizeof(db_user_time_t));
                    if (user_time_size < 1)
                    {
                        #if (DEBUG)
                            UM_DEBUG("######### %s: user_size is %d, \n", __func__, user_time_size);
                        #else
                            UM_DEBUG("%s-----fwrite usertimer.db user_size is %d.  L----%d\r\n", __func__,user_time_size,__LINE__);
                        #endif
                        
                        ret_status = ERROR_DB;
                    }
                }
                #if (DEBUG)//(Time_Group_DEBUG)
                    db_user_time_t user_time_read;
                    fseek(filefd, offset, SEEK_SET);
                    for(int i=0;i<2;i++)
                    {
                        int readSize = fread(&user_time_read, sizeof(db_user_time_t), 1, filefd);
                        #if(Time_Group_DEBUG)
                            UM_DEBUG("***************************************  readSize:%d\r\n",readSize);
                        #endif
                        if(readSize < 1)
                        ;
                        else
                        {
                        #if(Time_Group_DEBUG)
                            UM_DEBUG("put***************************************\r\n");                           
                            UM_DEBUG("user_time_read[%d].TpgID:%u\n", i,user_time_read.TpgID);
                            UM_DEBUG("user_time_read[%d].PassageMode:%u\n", i,user_time_read.PassageMode);
                            UM_DEBUG("user_time_read[%d].StartDate:%u\n", i,user_time_read.StartDate);
                            UM_DEBUG("user_time_read[%d].EndDate:%u\n", i,user_time_read.EndDate);
                            UM_DEBUG("user_time_read[%d].StartTime1:%u\n", i,user_time_read.StartTime1);
                            UM_DEBUG("user_time_read[%d].EndTime1:%u\n", i,user_time_read.EndTime1);
                            UM_DEBUG("user_time_read[%d].StartTime2:%u\n", i,user_time_read.StartTime2);
                            UM_DEBUG("user_time_read[%d].EndTime2:%u\n", i,user_time_read.EndTime2);
                            UM_DEBUG("user_time_read[%d].StartTime3:%u\n", i,user_time_read.StartTime3);
                            UM_DEBUG("user_time_read[%d].EndTime3:%u\n", i,user_time_read.EndTime3);
                            UM_DEBUG("user_time_read[%d].TimeMode:%d\r\n",i,user_time_read.TimeMode);
                            UM_DEBUG("user_time_read[%d].ApplyAllUsers:%d\r\n",i,user_time_read.ApplyAllUsers);
                            UM_DEBUG("***********************************************\r\n");
                        #endif
                        ;
                        }  
                    }                   
                #endif
            }
            else
                ret_status = ERROR_DB;
            memset(&user_time, 0x0, sizeof(db_user_time_t));
        }
#endif
        // fflush(filefd);
        // fsync(fileno(filefd));
    } while (0);
    return ret_status;
}
#endif
/**************************************************************************************
* FunctionName   : db_add_user_time()
* Description    : 新增user_data至users中，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:tpgid, user_time_data:时间策略表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_add_user_time(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
    #if (DEBUG)
    // int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_usertimefile > 0)
    {
        UM_DEBUG("s_usertimefile is not null! L---%u\r\n",__LINE__);
        s_usertimefile_close();
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);

    if(s_usertimefile < 0)
    {
        #if (DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- errNum:%d, reason:%s L---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return true;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usertimefile, sizeof(db_table_t), SEEK_SET);
#else
    um_fs_seek(s_usertimefile, 0, SEEK_SET);
#endif
    ret = db_user_time_serial(add, netorder, id, user_time_data, size, cachebuf, s_usertimefile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_usertimefile_close();
    file_unclock();
    return ret;
}
/**************************************************************************************
* FunctionName   : db_del_user_time()
* Description    : 删除users中的user_time，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:tpgid, user_time_data:时间策略表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_user_time(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
    #if (DEBUG)
    // int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_usertimefile > 0)
    {
        UM_DEBUG("s_usertimefile is not null! L---%u\r\n",__LINE__);
        s_usertimefile_close();
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usertimefile < 0)
    {
        #if (DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    // fseek(s_usertimefile, sizeof(db_table_t), SEEK_SET);
#endif
    ret = db_user_time_serial(add, netorder, id, user_time_data, size, cachebuf, s_usertimefile);
    #if (DEBUG)
        UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
    #endif
    s_usertimefile_close();
    file_unclock();                  
    return ret;
}
/**************************************************************************************
* FunctionName   : db_del_Alluser_time()
* Description    : 删除users中的user_time，并返回结果
* EntryParameter :  
                   cachebuf:用户索引表
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_Alluser_time(cache_buf_t *cachebuf)
{  
    #if (ENABLE_FILES_NOCACHE) 
    unused(cachebuf);
    #endif
    // int errNum = 0;
    if (!file_clock()) {
        return ERROR_DB;
    }
    if(s_usertimefile > 0)
    {
        UM_DEBUG("s_usertimefile is not null! L---%u\r\n",__LINE__);
        s_usertimefile_close();
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WB);
    if(s_usertimefile < 0)
    {
        #if(DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        int ret = um_fs_delete(DEFAULT_USERTIMEDB_FILENAME);
        if(ret != 0)
        {
            // errNum = errno;
            // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            #if (TINYDB_CARD_DEBUG)
            UM_DEBUG("%s---- remove file user_time.db error!  L---%d\r\n",__func__,__LINE__);
            #endif
            file_unclock();
            return ERROR_DB;
        }
        else
        {
            UM_DEBUG("%s---- remove file user_time.db success! L----%d\r\n",__func__, __LINE__);
            s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WB);
            if(s_usertimefile < 0)
            {
                #if(DEBUG)
                // errNum = errno;
                // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                #else
                UM_DEBUG("%s---- open file user_time.db error!  [L]---%d\r\n",__func__,__LINE__);
                #endif
                file_unclock();
                return ERROR_DB;
            }
        } 
    }  
    // db_dev_info_get()->user_time_count = 0;
    g_status->user_time_count = 0;
#if (!ENABLE_FILES_NOCACHE) 
    if(cachebuf)
        memset(cachebuf, 0x0,USER_TIMES_MAX*sizeof(cache_buf_t));
#else
    #if (ENABLE_USER_TIME_CACHE)
        if(cachebuf)
            memset(cachebuf, 0x0,USER_TIMES_MAX*sizeof(db_user_time_t));
    #endif
#endif
#if (ENABLE_CHECK_TABLE_HEADER) 
    init_table_header(s_usertimefile, DEFAULT_USERTIMEDB_FILENAME, sizeof(DEFAULT_USERTIMEDB_FILENAME), sizeof(db_user_time_t), false); 
#endif
    s_usertimefile_close();
    file_unclock();
    return ERROR_OK;
}
void tiny_db_user_time_init(void)
{
#if (1)
    if (um_fs_exist(DEFAULT_USERTIMEDB_FILENAME) == 1) //文件已存在
    {
        UM_DEBUG("filename:%s,existed\r\n", DEFAULT_USERTIMEDB_FILENAME);
        int file_size = um_fs_filesize(DEFAULT_USERTIMEDB_FILENAME);
        if(file_size < 0)
        {
            UM_DEBUG("get user_time file size fail.\r\n");
            s_usertimefile_close();
            return;
        }
        #if (ENABLE_CHECK_TABLE_HEADER)
        g_status->user_time_count = (file_size-sizeof(db_table_t))/sizeof(db_user_time_t);
        #else
        g_status->user_time_count = file_size/sizeof(db_user_time_t);
        #endif
        
        UM_DEBUG("success get filename:%s,file_size:%d,g_status->user_time_count:%d\n", DEFAULT_USERTIMEDB_FILENAME,file_size,g_status->user_time_count);
        return ;
    }
    s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
    if (s_usertimefile < 0)
    {
        UM_DEBUG("%s,um_fs_open faile! L---[%d]\r\n",__func__, __LINE__);
        s_usertimefile_close();
        return ;
    }
    int file_size = um_fs_filesize(DEFAULT_USERTIMEDB_FILENAME);
    if(file_size < 0)
    {
        UM_DEBUG("get user_time file size fail.\r\n");
        s_usertimefile_close();
        return;
    }
    #if (ENABLE_CHECK_TABLE_HEADER)
    g_status->user_time_count = (file_size-sizeof(db_table_t))/sizeof(db_user_time_t);
    #else
    g_status->user_time_count = file_size/sizeof(db_user_time_t);
    #endif
    
    UM_DEBUG("success get filename:%s,file_size:%d,g_status->user_time_count:%d\n", DEFAULT_USERTIMEDB_FILENAME,file_size,g_status->user_time_count);
    // int close_result = um_fs_close(s_cardsfile);
    // if(close_result < 0)
    //     UM_DEBUG("um_fs_close fail!L---[%d]\r\n", __LINE__);
#endif
#if 0
    db_user_time_t user_time1;
    do{
        s_usertimefile = um_fs_open(DEFAULT_USERTIMEDB_FILENAME, UM_FS_WRB);
        if (s_usertimefile < 0)
        {
            UM_DEBUG("um_fs_open faile! L---[%d]\r\n", __LINE__);
            s_usertimefile_close();
            return ;
        }
        int file_size = um_fs_filesize(DEFAULT_USERTIMEDB_FILENAME);
        if(file_size < 0)
        {
            UM_DEBUG("get card file size fail.\r\n");
            s_usertimefile_close();
            return;
        }
        UM_DEBUG("success get filename:%s,file_size:%d", DEFAULT_USERTIMEDB_FILENAME , file_size);
    #if (!ENABLE_FILES_NOCACHE)       
        #if (USER_TIMES_CACHE_INDEX)
            if(user_times)
                free(user_times);
            user_times = (cache_buf_t *)malloc(USER_TIMES_MAX * sizeof(cache_buf_t));
            if (user_times == NULL)
            {
                UM_DEBUG("user_times malloc error! L---[%d]\r\n", __LINE__);
                s_usertimefile_close();
                return ;
            }
            memset(user_times, 0, USER_TIMES_MAX * sizeof(cache_buf_t));
        #else
            if(user_time_buf)
                free(user_time_buf);
            user_time_buf = (db_user_time_t *)malloc(USER_TIMES_MAX * sizeof(db_user_time_t));
            if (user_time_buf == NULL)
            {
                UM_DEBUG("user_time_buf malloc error! L---[%d]\r\n", __LINE__);
                s_usertimefile_close();
                return ;
            }
            memset(user_time_buf, 0, USER_TIMES_MAX * sizeof(db_user_time_t));
        #endif
    #else
        #if (ENABLE_USER_TIME_CACHE)
            if(user_time_buf)
                free(user_time_buf);
            user_time_buf = (db_user_time_t *)malloc(USER_TIMES_MAX * sizeof(db_user_time_t));
            if (user_time_buf == NULL)
            {
                UM_DEBUG("user_time_buf malloc error! L---[%d]\r\n", __LINE__);
                s_usertimefile_close();
                return ;
            }
            memset(user_time_buf, 0, USER_TIMES_MAX * sizeof(db_user_time_t));  
        #endif
    #endif
    #if (ENABLE_CHECK_TABLE_HEADER)
        um_fs_seek(s_usertimefile, sizeof(db_table_t), SEEK_SET);
    #endif
        for (int i = 0; i < USER_TIMES_MAX; i++)
        {
            int readSize = um_fs_read(s_usertimefile, &user_time1, sizeof(db_user_time_t));
            if((readSize == 0) && (((i+1)*sizeof(db_user_t)) >= (uint32_t)file_size))
            {
                UM_DEBUG("read user_times file end.\n");
                UM_DEBUG(" read user_times fail filename:%s\n", DEFAULT_USERTIMEDB_FILENAME);
                break;
            }
            if ((user_time1.TpgID != TPGID_BE_DELETE) && (user_time1.TpgID != TPGID_BE_VAILD))//0xffffffff
            {
            #if (USER_TIMES_CACHE_INDEX) 
                user_times[i].m_pair.m_key = user_time1.TpgID;
                user_times[i].m_pair.m_offset = (um_fs_seek(s_usertimefile, 0, UM_FS_SEEK_CUR) - sizeof(db_user_time_t));//(ftell(s_usertimefile) - sizeof(db_user_time_t));
                // g_user_time_count++;
            #else
                #if (ENABLE_USER_TIME_CACHE)
                memcpy(&user_time_buf[i], &user_time1, sizeof(db_user_time_t));
                #endif
            #endif
                #if (ENABLE_CACHE_COUNT)
                g_status->user_time_count++;
                #endif
                /*
                // UM_DEBUG("user1.user_id:%u,user1.m_start_time:%u,user1.m_stop_time:%u,user1.access:%u,user1.group:%d,user1.disable:%d,user1.name:%s\r\n",user1.user_id\
                // ,user1.m_start_time,user1.m_stop_time,user1.access,user1.group,user1.disable,user1.name);
                */
            }
#if (DEBUG)
            UM_DEBUG("%s-----> user_times[%d].m_pair.m_key:%u.\r\n", __func__, i, user_times[i].m_pair.m_key);
            UM_DEBUG("%s-----> user_times[%d].m_pair.m_offset:%u.\r\n", __func__, i, user_times[i].m_pair.m_offset);
#endif
        }
        UM_DEBUG("%s-----> g_status->user_time_count:%d\r\n",__func__, g_status->user_time_count);

    }while(0);
#endif
    s_usertimefile_close();
    UM_DEBUG("init user_times file end.\n");
    return ;
}
/**************************************************************************************
* FunctionName   : seek_TPDID_index()
* Description    : 查找TpgID中所有的策略id，并返回数量
* EntryParameter : *TpgID: user_time, cachebuf:用户表索引users
* ReturnValue    : index:查找到的时间策略表下标
**************************************************************************************/
int seek_TPDID_index(uint8_t *TpgID)
{
    int index = 0;
    for (; index < USER_TIMES_MAX; index++)
    {
        #if (DEBUG)
        UM_DEBUG("%s------>TpgID[%d]: %d\r\n",__func__, index, TpgID[index]);
        #endif
        if (TpgID[index] == 0)
        {
            break;
        }
    }
    return index;
}
/**
 * @FunctionName   : nowIsInDate()
 * @Description    : 判断当前时间是否落在指定日期段之内
 * @param user_time			时间策略表
 * @param timestamp         当前时间戳
 * @return
 */
static bool nowIsInDate(db_user_time_t *user_time, uint32_t timestamp)
{
    bool in = false;
    if(user_time == NULL || timestamp == 0)
        return false;
    if (timestamp >= user_time->StartDate && timestamp <= user_time->EndDate + 24 * 60 * 60) //先判断是否在指定日期内,结束时间多加24个小时
    {
        in = true;
    }
    return in;
}
/**
 * @FunctionName   : nowIsInTime()
 * @Description    : 判断当前时间是否落在指定星期值
 * @param user_time			时间策略表
 * @param tm_wday           rtc time 中 tm_wday
 * @param weekDays
 * @return
 */
static bool nowIsInWeekDay(db_user_time_t *user_time, int tm_wday)
{
    if (user_time == NULL)
        return false;
    for (int loop = 0; loop < 7; loop++)
    {
        if (user_time->WeekDays[loop] == tm_wday) //当前指定星期值
            return true;
    }
    return false;
}
/**
 * @FunctionName   : nowIsInTime()
 * @Description    :判断当前时间是否在指定时间段内
 * @param user_time			时间策略表
 * @param time              rtc时间格式
 * @return
 */
static bool nowIsInTime(db_user_time_t *user_time, struct tm time)
{
    bool in = false;
    if(user_time == NULL)
        return in;
    #if (Time_Group_DEBUG)
        UM_DEBUG("Current time 1:%d.L----%d\n", time.tm_hour * 60 + time.tm_min,__LINE__);
    #endif
    if (((time.tm_hour * 60 + time.tm_min) < user_time->StartTime1) || ((time.tm_hour * 60 + time.tm_min) > user_time->EndTime1))
    {
        #if (Time_Group_DEBUG)
            UM_DEBUG("Current time 2:%d.L----%d\n", time.tm_hour * 60 + time.tm_min, __LINE__);
        #endif
        if ((user_time->StartTime2 != 0) && (user_time->EndTime2 != 0))
        {
            if (((time.tm_hour * 60 + time.tm_min) < user_time->StartTime2) || ((time.tm_hour * 60 + time.tm_min) > user_time->EndTime2))
            {
                // enable_Passage = false;
                #if (Time_Group_DEBUG)
                    UM_DEBUG("Current time 3:%d.L----%d\n", time.tm_hour * 60 + time.tm_min, __LINE__);
                #endif
                if ((user_time->StartTime3 != 0) && (user_time->EndTime3 != 0))
                {
                    if (((time.tm_hour * 60 + time.tm_min) < user_time->StartTime3) || ((time.tm_hour * 60 + time.tm_min) > user_time->EndTime3))
                    {
                        // enable_Passage = false;
                        #if(Time_Group_DEBUG)
                            UM_DEBUG("Don't open the door.L---%d\n", __LINE__); //不开门
                        #endif
                    }
                    else
                    {
                        in = true;
                        #if(Time_Group_DEBUG)//在第三种时间段内
                            UM_DEBUG("During the third time period.L---%d\n", __LINE__);
                        #endif
                    }
                }
            }
            else
            {
                in = true;
                #if(Time_Group_DEBUG)//在第二种时间段内
                    UM_DEBUG("During the second time period.L----%d\n", __LINE__);
                #endif
            }
        }
    }
    else{
        in = true;
        #if(Time_Group_DEBUG)//在第一种时间段内
            UM_DEBUG("During the first time period.L----%d\n", __LINE__);
        #endif 
    }
    return in;
}
/**************************************************************************************
* FunctionName   : check_time_once()
* Description    : 查找时间策略表中相关的时间测录并比较当前时间
* EntryParameter : count: 时间策略个数, user_time:时间策略表，time：当前时间结构体，timestamp:当前时间戳
* ReturnValue    : 查找比对结果
**************************************************************************************/
static bool check_time_once(uint8_t count, db_user_time_t *user_time, uint32_t timestamp, struct tm time)
{
    unused(count);
    bool enable_Passage = false;
    // bool disable_Passage = false;
    uint8_t Day_week_flag  = 0;  // 查询时间段 按日期还是星期
    if(user_time == NULL)
        return false;
    if (user_time->TimeMode == 1) //时间模式， 0：按日期  1：按星期 2: 按区间
    {
        #if (Time_Group_DEBUG)
        UM_DEBUG("By week, check the schedule, TpgID:%d\r\n", user_time->TpgID);
        #endif
    #if 0
        for (int loop = 0; loop < 7; loop++)//(sizeof(user_time[0].WeekDays))
        {
            #if (Time_Group_DEBUG)
                UM_DEBUG("user_time.WeekDays[%d]:%u\n", user_time->WeekDays[loop],loop);
                UM_DEBUG("time.tm_wday:%u\n", time.tm_wday);
            #endif
            
            if (user_time->WeekDays[loop] == time.tm_wday) //当前星期值
            {
                #if (Time_Group_DEBUG)
                    UM_DEBUG("当前的时间1:%d\n", time.tm_hour * 60 + time.tm_min);
                #endif
                if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime1) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime1))
                {
                    // enable_Passage = false;
                    #if (Time_Group_DEBUG)
                        UM_DEBUG("当前的时间2:%d\n", time.tm_hour * 60 + time.tm_min);
                    #endif
                    if ((user_time->StartTime2 != 0) && (user_time->EndTime2 != 0))
                    {
                        if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime2) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime2))
                        {
                            // enable_Passage = false;
                            #if (Time_Group_DEBUG)
                                UM_DEBUG("当前的时间3:%d\n", time.tm_hour * 60 + time.tm_min);
                            #endif
                            if ((user_time->StartTime3 != 0) && (user_time->EndTime3 != 0))
                            {
                                if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime3) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime3))
                                {
                                    // enable_Passage = false;
                                    #if(Time_Group_DEBUG)
                                        UM_DEBUG("不在三个时间段内，不开门\n");
                                    #endif
                                }
                                else
                                {
                                    enable_Passage = true;
                                    #if(Time_Group_DEBUG)
                                        UM_DEBUG("在第三种时间段内，开门\n");
                                    #endif
                                        break; 
                                }
                            }
                        }
                        else
                        {
                            enable_Passage = true;
                            #if(Time_Group_DEBUG)
                                UM_DEBUG("在第二种时间段内，开门\n");
                            #endif
                                break; 
                        }
                    }
                }
                else{
                    enable_Passage = true;
                    #if(Time_Group_DEBUG)
                        UM_DEBUG("在第一种时间段内，开门\n");
                    #endif 
                        break; 
                }
                break;
            }
            else
            {
                #if(Time_Group_DEBUG)
                    UM_DEBUG("不在指定星期%d,不开门\n",user_time->WeekDays[loop]); //不在指定星期几，不开门
                    UM_DEBUG("user_time[i].WeekDays[loop] != time.tm_wday\r\n");
                #endif
            }
        }
    #else
        if(nowIsInWeekDay(user_time, time.tm_wday))
            enable_Passage = nowIsInTime(user_time, time);
    #endif
        if(enable_Passage)
        {
            return enable_Passage;
        }    
    }
    else if(user_time->TimeMode == 2) //按区间 不可通行比对
    {
        #if (Time_Group_DEBUG)//按区间，查询时间表
            UM_DEBUG("Query schedule by interval, TpgID:%d\r\n", user_time->TpgID);
            UM_DEBUG("current timestamp:%u\n", timestamp);
            UM_DEBUG("user_time->StartDate:%u\n", user_time->StartDate);
            UM_DEBUG("user_time->EndDate:%u\n", user_time->EndDate + 24 * 60 * 60);
            UM_DEBUG("starttime1_stamp: %u stoptime1_stamp: %u\r\n", (user_time->StartDate+user_time->StartTime1*60), (user_time->EndDate+user_time->EndTime1*60));
        #endif
        // if (timestamp >= user_time->StartDate && timestamp <= (user_time->EndDate + 24 * 60 * 60)) //先判断是否在指定日期内,结束时间多加24个小时
        if(nowIsInDate(user_time, timestamp))
        {
            if((timestamp < (user_time->StartDate+user_time->StartTime1*60)) || (timestamp > (user_time->EndDate+user_time->EndTime1*60)))
            {
                enable_Passage = false;
            }
            else
            {
                enable_Passage = true;
                #if (Time_Group_DEBUG)
                    UM_DEBUG("Within the first interval segment 1, the door cannot be opened.L----%d\n", __LINE__);//在第一种区间段内1,不可开门
                #endif
                return enable_Passage;
            }
        }
    }
    else //按日期比对
    {
        #if (Time_Group_DEBUG)
            UM_DEBUG("Query schedule by date, TpgID:%d\r\n", user_time->TpgID);
        #endif
        // if (timestamp >= user_time->StartDate && timestamp <= user_time->EndDate + 24 * 60 * 60) //先判断是否在指定日期内,结束时间多加24个小时
        if(nowIsInDate(user_time, timestamp))
        {
            for (uint8_t loop = 0; loop < (sizeof(user_time->WeekDays)); loop++)
            {
                #if (DEBUG)
                    UM_DEBUG("user_time[%d].WeekDays[loop]:%u\n", loop, user_time->WeekDays[loop]);
                    UM_DEBUG("time.tm_wday:%u\n", time.tm_wday);
                #endif
                if(user_time->WeekDays[loop] != 0)
                    break;
                Day_week_flag =  1;  //按日期
            }
            #if (Time_Group_DEBUG)
            UM_DEBUG("%d Day_week_flag: %d\r\n", __LINE__, Day_week_flag);
            #endif
            if(Day_week_flag)
            {                                                     
                #if (Time_Group_DEBUG)
                    UM_DEBUG("1 Current time:%d\n", time.tm_hour * 60 + time.tm_min);
                #endif
            #if 0
                if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime1) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime1))
                {
                    // enable_Passage = false;
                    #if (DEBUG)
                        UM_DEBUG("2当前的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                    #endif
                    if ((user_time->StartTime2 != 0) && (user_time->EndTime2 != 0))
                    {
                        if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime2) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime2))
                        {
                            // enable_Passage = false;
                            #if (DEBUG)
                                UM_DEBUG("3当前的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                            #endif
                            if ((user_time->StartTime3 != 0) && (user_time->EndTime3 != 0))
                            {
                                if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime3) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime3))
                                {
                                    // enable_Passage = false;
                                    #if(Time_Group_DEBUG)
                                        UM_DEBUG("不开门\n"); //不开门
                                    #endif
                                }
                                else
                                {
                                    enable_Passage = true;
                                    #if(Time_Group_DEBUG)
                                        UM_DEBUG("在第三种时间段内1,开门\n");
                                    #endif
                                        // break; //在第三种时间段内，开门
                                    return enable_Passage;
                                }
                            }
                        }
                        else
                        {
                            enable_Passage = true;
                            #if(Time_Group_DEBUG)
                                UM_DEBUG("在第二种时间段内1,开门\n");
                            #endif
                                // break; //在第二种时间段内，开门
                            return enable_Passage;
                        }
                    }
                }
                else
                {
                    enable_Passage = true;
                    #if(Time_Group_DEBUG)
                        UM_DEBUG("在第一种时间段内1,开门\n");
                    #endif
                    return enable_Passage;
                }
            #else
                enable_Passage = nowIsInTime(user_time, time);
            #endif
                return enable_Passage;
            }
            else
            {
            #if 0
                for (int loop = 0; loop < (sizeof(user_time->WeekDays)); loop++)
                {
                    if (user_time->WeekDays[loop] == time.tm_wday) //按星期
                    {
                        #if (DEBUG)
                            UM_DEBUG("当前的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                        #endif
                        if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime1) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime1))
                        {
                            // enable_Passage = false;
                            #if (DEBUG)
                                UM_DEBUG("当前的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                            #endif
                            if ((user_time->StartTime2 != 0) && (user_time->EndTime2 != 0))
                            {
                                if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime2) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime2))
                                {
                                    // enable_Passage = false;
                                    #if (DEBUG)
                                        UM_DEBUG("当前的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                                    #endif
                                    if ((user_time->StartTime3 != 0) && (user_time->EndTime3 != 0))
                                    {
                                        if ((time.tm_hour * 60 + time.tm_min < user_time->StartTime3) || (time.tm_hour * 60 + time.tm_min > user_time->EndTime3))
                                        {
                                            // enable_Passage = false;
                                            #if(Time_Group_DEBUG)
                                                UM_DEBUG("不开门\n"); //不开门
                                            #endif
                                        }
                                        else
                                        {
                                            enable_Passage = true;
                                            #if(Time_Group_DEBUG)
                                                UM_DEBUG("在第三种时间段内，开门\n");
                                            #endif
                                                break; //在第三种时间段内，开门
                                        }
                                    }
                                }
                                else
                                {
                                    enable_Passage = true;
                                    #if(Time_Group_DEBUG)
                                        UM_DEBUG("在第二种时间段内，开门\n");
                                    #endif
                                        break; //在第二种时间段内，开门
                                }
                            }
                            else
                            {
                                #if(Time_Group_DEBUG)
                                    UM_DEBUG("enable_Passage = %d\r\n",enable_Passage);
                                #endif
                            }                       
                        }else{
                            enable_Passage = true;
                            #if(Time_Group_DEBUG)
                                UM_DEBUG("在第一种时间段内，开门\n");
                            #endif 
                                break; //在第一种时间段内，开门
                        }                        
                        break;
                    }
                    else
                    {
                        // UM_DEBUG("不在指定星期几，不开门\n"); //不在指定星期几，不开门
                        #if(Time_Group_DEBUG)
                            UM_DEBUG("user_time[i].WeekDays[loop] != time.tm_wday\r\n");
                        #endif
                    }
                }
            #else
                if(nowIsInWeekDay(user_time, time.tm_wday))
                    enable_Passage = nowIsInTime(user_time, time);
            #endif 
                if(enable_Passage)
                {
                    return enable_Passage;
                }   
            }
        }
        else
        {
            ;
        }
        return enable_Passage;
    }
    return enable_Passage;
}
/**************************************************************************************
* FunctionName   : find_time_strategy()
* Description    : 查找时间策略表中相关的时间策略并比较当前时间
* EntryParameter : count: 时间策略个数, user_time:时间策略表，time：当前时间结构体，mode:通行/不可通行
* ReturnValue    : 查找比对结果, true:可通行， false:不可通行
**************************************************************************************/
static bool find_time_strategy(uint8_t count, db_user_time_t *user_time, uint32_t timestamp, struct tm time)
{
    bool enable_Passage = false;
    bool disable_Passage = false;
    // uint8_t Day_week_flag  = 0;  // 查询时间段 按日期还是星期
    // uint8_t PassageMode = 0;
    uint8_t t_count =0;  //不可通行时间策略计数
    db_user_time_t user_time_t[USER_TIMES_MAX];//不可通行缓存表
    uint8_t s_count =0;  //可通行时间策略计数
    db_user_time_t user_time_s[USER_TIMES_MAX];//可通行缓存表

    if((count <= 0) || (user_time == NULL))
        return true;

    for(int i = 0; i < count; i++)
    {
        #if (Time_Group_DEBUG)
        UM_DEBUG("find_time_strategy-----> user_time[%d].TpgID: %d\r\n", i,user_time[i].TpgID);
        UM_DEBUG("find_time_strategy-----> user_time[%d].PassageMode: %d\r\n", i,user_time[i].PassageMode);
        #endif
        if (user_time[i].PassageMode == 0) //不允许通行的时间策略
        {
            memcpy(&user_time_t[t_count], &user_time[i], sizeof(db_user_time_t));
            t_count++;
        }
        else if (user_time[i].PassageMode == 1)//可通行时间策略
        {
            memcpy(&user_time_s[s_count], &user_time[i], sizeof(db_user_time_t));
            s_count++;
        }
    }
    #if (Time_Group_DEBUG)
    UM_DEBUG("find_time_strategy()-> t_count : %d, s_count:%d\r\n", t_count, s_count);
    #endif
    if(t_count > 0)
    {
        #if (Time_Group_DEBUG)//查询不可通行时间组
        UM_DEBUG("Query the non passable time group.t_count:%d\r\n", t_count);
        #endif
        for(int i = 0; i < t_count; i++)
        {
            disable_Passage = check_time_once(t_count, &user_time_t[i], timestamp, time);
            #if (Time_Group_DEBUG)
            UM_DEBUG("find_time_strategy   disable_Passage: %d\r\n", disable_Passage);
            #endif
            if(disable_Passage)
            {
                #if (Time_Group_DEBUG)
                UM_DEBUG("Within the non passable time group, non passable.L----%d\r\n",__LINE__);//不可通行时间组内，不可通行
                #endif
                return false;
            }   
        }
    }
    if(s_count > 0)
    {
        #if (Time_Group_DEBUG)//查询可通行时间组
        UM_DEBUG("Query the passable time group.s_count:%d\r\n", s_count);
        #endif
        for(int i = 0; i < s_count; i++)
        {
            enable_Passage = check_time_once(s_count, &user_time_s[i], timestamp, time);
            #if (Time_Group_DEBUG)
            UM_DEBUG("find_time_strategy    enable_Passage: %d\r\n", enable_Passage);
            #endif

            if(enable_Passage)
            {
                #if (Time_Group_DEBUG)
                UM_DEBUG("Within the allowable time group, passage is permitted\r\n");//可通行时间组内，可通行
                #endif
                return true;
            }       
        }
    }
    else
    {
        #if (Time_Group_DEBUG)
            UM_DEBUG("find_time_strategy   No passable time group L----%d\r\n", __LINE__);
        #endif
        return true;
    }

    return false;
}
#if(DEVICE_TYPE == DEV_MCHINE || DEVICE_TYPE == DEV_CONTROLER)
    #if(enabled_4G || ENABLE_LTE_PPPOS || DEV_TIME_STRATEGY_CUSTOMIZATION)
/**
 * FunctionName    : find_time_strategy()
 *  Description    : 查找当前用户是否在时间表内有开门权限。
 * @param card			卡号/密码
 * @param user_id		用户ID
 * @param mode          1：卡号、0：密码
 * @return
 */
void check_time_passage(uint32_t card, uint32_t user_id, bool mode)    
{
    #if (!ENBALE_EVENT_LOG_T)
        unused(card);
    #endif
    // char time_buf[20]= {0};
    struct tm time;
    memset(&time, 0, sizeof(time));
    // struct tm time_tmp;
    uint32_t timestamp = 0;
    // uint32_t user_time_start_stamp = 0;
    // uint32_t user_time_end_stamp = 0;
    #if (USER_DB_ENABLE)
    extern cache_buf_t *users;
    #endif
    #if (USER_TIME_DB_ENABLE)
    extern cache_buf_t *user_times;
    #endif
    db_user_t user_data = {0};
    db_user_time_t user_time[USER_TIMES_MAX]= {0};
    uint8_t enable_Passage = 0;
    // uint8_t disable_Passage = 0;
    // uint8_t Day_week_flag  = 0;  // 查询时间段 按日期还是星期
    // uint8_t No_passage_flag = 0; 
    #if (Time_Group_DEBUG)
        UM_DEBUG("check_time_passage------>  user_id:%u.\r\n", user_id);
    #endif
    if (!(db_find_user(user_id, &user_data, users)))
    {
        beep_serial(3, 100);
        #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
        fdb_event_log_append(EVENT_VF_ILLEGAL,card, user_id);
        #endif
        #if (Time_Group_DEBUG)
            UM_DEBUG("User not found.L-----%d\n", __LINE__);
        #endif
        return;
    }
    #if (Time_Group_DEBUG)
    UM_DEBUG("user_data.disable = %d, user_data.PassageMode = %d\r\n",user_data.disable, user_data.PassageMode);
    #endif

    if (!(user_data.disable))//用户非黑名单时
    {
        #if (RTC)
        timestamp = rtc_get_time_pcf8563(&time);
        #else
        timestamp = um_rtc_get_current_time();
        #endif
    #if (Time_Group_DEBUG)
        UM_DEBUG("user_id:%u\n", user_id);
        UM_DEBUG("timestamp:%u\n", timestamp);
        UM_DEBUG("m_start_time:%u\n", user_data.m_start_time);
        UM_DEBUG("m_stop_time:%u\n", user_data.m_stop_time);
    #endif
        if ((user_data.m_start_time != 0) && (user_data.m_stop_time != 0))
        {
            if(user_data.PassageMode == 1)     //允许通行
            {
                if((timestamp >= user_data.m_start_time) && (timestamp <= user_data.m_stop_time))  //判断访客 有效时间 
                {
                    // goto passage;  
                    enable_Passage = 1; // 有效期内再查找时间通行组                        
                }
                else
                {
                    goto No_passage;
                }
            }
            else
            {
                if ((timestamp >= user_data.m_start_time ) && (timestamp <= user_data.m_stop_time)) 
                { 
                    goto No_passage;   
                }
            } 
        }
        /*若用户中的有效时间皆为0， 则查用户关联的时间策略表*/ 
        #if (DEBUG)
        UM_DEBUG("check_time_passage------>\r\n");
        for(int y=0; y<8;y++)
        {
            UM_DEBUG("user_data.TpgID[%d]: %d\r\n",y, user_data.TpgID[y]);
            // usleep(100);
        } 
        #endif                 
        int count = db_find_user_time(user_data.TpgID, user_time, user_times);
        #if(Time_Group_DEBUG)
            UM_DEBUG("%s  count2 = %d, L----%d\n", __func__,count,__LINE__);
        #endif
        
        if(count > 0)
        {
            enable_Passage = find_time_strategy(count, user_time, timestamp, time);
        }
        else  //未找到用户个人策略，遍历策略表,查询适用于所有用户的时间表 
        {
            #if(Time_Group_DEBUG)
            UM_DEBUG("User's personal policy not found. Traverse the policy table and query the schedule applicable to all users.L---%d.\r\n",__LINE__);
            #endif
            count = db_find_all_user_time(user_time, user_times);
            if(count > 0)
            {
                enable_Passage = find_time_strategy(count, user_time, timestamp, time);
            }
            else{ //默认设备无时间策略时，未找到用户个人策略&未找到应用所有人的策略，可通行可通行。
                #if(Time_Group_DEBUG)
                UM_DEBUG("User personal policy not found&policy for app owner not found, passable.L----%d\r\n", __LINE__);
                #endif
                enable_Passage = 1;
            }    
        }   
    }
    else
    {
        beep_serial(2, 100);
        #if(Time_Group_DEBUG)
            UM_DEBUG("blacklisted user.L----%d\n", __LINE__);
        #endif
        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            fdb_event_log_append(EVENT_BLACKFLG, card, user_id);
        #endif
        return;
    }
    
    if (enable_Passage)
    {
    #if(Time_Group_DEBUG)
        UM_DEBUG("enable_Passage1 = %d\r\n",enable_Passage);
    #endif
    // passage:
            #if(Time_Group_DEBUG)
                UM_DEBUG("Can open the door, within the validity period.L---%d\n", __LINE__); //可开门,有效期内
            #endif
            Open_allow();
            relay_open(db_dev_info_get()->open_lock_time);
            if(mode)
            {
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_OK,card, user_id);
                #endif
            }
            else
            {
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(ECENT_PW_OPENDOOR,card, user_id);
                #endif
            } 
            #if (ENABLE_REQUEST_CONTROL)
            mqtt_send_control_request();
            #endif 
    }
    else
    {
    No_passage:            
                beep_serial(2, 100);
                #if(Time_Group_DEBUG)
                    UM_DEBUG("Cannot open the door, no permission.L---%d\n", __LINE__); //不可开门，无权限
                #endif
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                if(mode)
                {                               
                    fdb_event_log_append(EVENT_ILLEGALTIME_ERROR,card, user_id);
                }                            
                else
                {
                    fdb_event_log_append(EVENT_PASSWORD_ERROR,card, user_id);                               
                }
                #endif
    }
}

extern uint16_t Real_Time_detection;
/**************************************************************************************
* FunctionName   : find_time_strategy_nonc()
* Description    : 查找时间策略表中相关的时间策略并比较当前时间,是否符合常开/常闭时间点
* EntryParameter : count: 时间策略个数, user_time:时间策略表，timestamp：时间戳，time：当前时间结构体
* ReturnValue    : 查找比对结果, 1:常开， 3:常闭
**************************************************************************************/
#if (RTC)
static uint8_t find_time_strategy_nonc(uint8_t count, db_user_time_t *user_time, uint32_t timestamp, struct tm time)
{
    uint8_t Open_Instruction_flag = 0;
    uint8_t Day_week_flag = 0;  // 允许查询时间段
    uint8_t t_count = 0;  //不可通行时间策略计数
    uint8_t s_count = 0;  //常开时间策略计数
    db_user_time_t user_time_t[USER_TIMES_MAX];//不可通行缓存表
    db_user_time_t user_time_s[USER_TIMES_MAX];//常开通行缓存表
    if((count <= 0) || (user_time == NULL))
        return 0;
    for(int i = 0; i < count; i++)
    {
        #if (Time_Group_DEBUG)
        UM_DEBUG("find_time_strategy-----> user_time[%d].TpgID: %d\r\n", i,user_time[i].TpgID);
        UM_DEBUG("find_time_strategy-----> user_time[%d].PassageMode: %d\r\n", i,user_time[i].PassageMode);
        #endif
        if (user_time[i].PassageMode == 0) //不允许通行的时间策略
        {
            memcpy(&user_time_t[t_count], &user_time[i], sizeof(db_user_time_t));
            t_count++;
        }
        else if (user_time[i].PassageMode == 2)//常开通行时间策略
        {
            memcpy(&user_time_s[s_count], &user_time[i], sizeof(db_user_time_t));
            s_count++;
        }
    }
    if(t_count > 0)
    {
        for(uint8_t i=0;i<t_count;i++)
        {
            if (user_time_t[i].PassageMode == 0) //不可通行
            {
                #if (Time_Group_DEBUG)
                    UM_DEBUG("%s---->常闭时间表。i:%d user_time_t[%d].TpgID:%d \r\n", __func__, i,i,user_time_t[i].TpgID);
                #endif
                if (user_time_t[i].TimeMode) //时间模式， 0：按日期  1：按星期
                {
                    if(nowIsInWeekDay(&user_time_t[i], time.tm_wday) && nowIsInTime(&user_time_t[i], time))
                        Open_Instruction_flag = 3;                   
                    if(Open_Instruction_flag)
                    {
                        return Open_Instruction_flag;
                    }
                }
                else //按日期比对
                {
                    // if (timestamp >= user_time[i].StartDate && timestamp <= user_time[i].EndDate + 24 * 60 * 60) //先判断是否在指定日期
                    if(nowIsInDate(&user_time_t[i], timestamp))
                    {
                        for (uint8_t loop = 0; loop < (sizeof(user_time_t[i].WeekDays)); loop++)
                        {
                            if(user_time_t[i].WeekDays[loop] != 0)
                            break;
                            Day_week_flag =  1;  //按日期
                        }
                        if(!Day_week_flag) //按星期
                        {                            
                            if(nowIsInWeekDay(&user_time_t[i], time.tm_wday) && nowIsInTime(&user_time_t[i], time))
                                Open_Instruction_flag = 3;
                            
                            if(Open_Instruction_flag)
                            {
                                return Open_Instruction_flag;
                            }
                        }
                        else
                        {      
                            if(nowIsInTime(&user_time_t[i], time))
                            {
                                Open_Instruction_flag = 3;   //常闭模式
                                return Open_Instruction_flag;
                            }                              
                        }                                                                
                    }
                }
            }
        }
    }
    if(s_count > 0)
    {
        Open_Instruction_flag = 0;
        Day_week_flag = 0;
        for(uint8_t i=0;i<s_count;i++)
        {
            if (user_time_s[i].PassageMode == 2) //常开
            {
                #if (Time_Group_DEBUG)
                    UM_DEBUG("%s---->常开时间表。i:%d user_time_s[%d].TpgID:%d \r\n", __func__, i,i,user_time_s[i].TpgID);
                #endif
                if (user_time_s[i].TimeMode) //时间模式， 0：按日期  1：按星期
                {
                    if(nowIsInWeekDay(&user_time_s[i], time.tm_wday) && nowIsInTime(&user_time_s[i], time))
                        Open_Instruction_flag = 1;
                    
                    if(Open_Instruction_flag)
                    {
                        return Open_Instruction_flag;
                    }                                
                }
                else //按日期比对
                {
                    // if (timestamp >= user_time[i].StartDate && timestamp <= user_time[i].EndDate + 24 * 60 * 60) //先判断是否在指定日期
                    if(nowIsInDate(&user_time_s[i], timestamp))
                    {
                        for (uint8_t loop = 0; loop < (sizeof(user_time_s[i].WeekDays)); loop++)
                        {
                            if(user_time_s[i].WeekDays[loop] != 0)
                            break;
                            Day_week_flag =  1;  //按日期
                        }
                        if(!Day_week_flag) //按星期
                        {
                            if(nowIsInWeekDay(&user_time_s[i], time.tm_wday) && nowIsInTime(&user_time_s[i], time))
                                Open_Instruction_flag = 1;
                            
                            if(Open_Instruction_flag)
                            {
                                return Open_Instruction_flag;
                            }
                        }
                        else
                        {
                            if(nowIsInTime(&user_time_s[i], time))
                            {
                                Open_Instruction_flag = 1;   //常开模式
                                return Open_Instruction_flag;
                            }
                        }
                    }                       
                }
            }
        }
    }
    return Open_Instruction_flag;
}
#endif
void Check_Real_Time(void)
{
    #if (RTC)
    // uint8_t enable_Passage = 0;
    // uint8_t disable_Passage = 0;
    static uint8_t Open_Instruction_flag_last = 0;
    // uint8_t Day_week_flag = 0;  // 允许查询时间段
    uint8_t Open_Instruction_flag = 0;
    uint32_t timestamp = 0;
    uint16_t Real_Time_count = 0;
    struct tm time;
    extern cache_buf_t *user_times;
    db_user_time_t user_time[USER_TIMES_MAX]= {0};

    int count = db_find_all_user_time(user_time, user_times);
    uint8_t normal_mode = 1;
    #if (RTC)
    timestamp = rtc_get_time_pcf8563(&time);
    #else
    timestamp = um_rtc_get_current_time();
    #endif
    #if (Time_Group_DEBUG)
    UM_DEBUG("RTC  timestamp:%u\n", timestamp);
    UM_DEBUG("%s------> 设备常开、常闭检测，应用于所有人的时间表 count: %d\r\n", __func__, count);
    #endif
    if (count > 0)
    {
        for (uint8_t i = 0; i < count; i++)
        {
            if(user_time[i].PassageMode == 4) //常闭时间策略
            {
                Open_Instruction_flag = 3;
                normal_mode = 0;
                break; 
            }
        }
        if(normal_mode)
        {
            #if 0
            for (int i = 0; i < count; i++)
            {
                #if (Time_Group_DEBUG)
                    UM_DEBUG("现在的时间:%d\n", time.tm_hour * 60 + time.tm_min);
                    UM_DEBUG("user_time[%d].PassageMode:%u\n", i, user_time[i].PassageMode);
                    UM_DEBUG("user_time[%d].StartDate:%u\n", i, user_time[i].StartDate);
                    UM_DEBUG("user_time[%d].EndDate:%u\n", i, user_time[i].EndDate);
                    UM_DEBUG("user_time[%d].StartTime1:%u\n", i, user_time[i].StartTime1);
                    UM_DEBUG("user_time[%d].EndTime1:%u\n", i, user_time[i].EndTime1);
                    UM_DEBUG("user_time[%d].StartTime2:%u\n", i, user_time[i].StartTime2);
                    UM_DEBUG("user_time[%d].EndTime2:%u\n", i, user_time[i].EndTime2);
                    UM_DEBUG("user_time[%d].StartTime3:%u\n", i, user_time[i].StartTime3);
                    UM_DEBUG("user_time[%d].EndTime3:%u\n", i, user_time[i].EndTime3);
                    UM_DEBUG("user_time[%d].TimeMode:%d\r\n",i, user_time[i].TimeMode);
                #endif
                if (user_time[i].PassageMode == 0) //不可通行
                {
                    #if (Time_Group_DEBUG)
                        UM_DEBUG("%s---->常闭时间表。i:%d user_time[%d].TpgID:%d \r\n", __func__, i,i,user_time[i].TpgID);
                    #endif
                    if (user_time[i].TimeMode) //时间模式， 0：按日期  1：按星期
                    {
                        if(nowIsInWeekDay(&user_time[i], time.tm_wday) && nowIsInTime(&user_time[i], time))
                            Open_Instruction_flag = 3;
                        
                        if(Open_Instruction_flag)
                        {
                            break;
                        }
                    }
                    else //按日期比对
                    {
                        // if (timestamp >= user_time[i].StartDate && timestamp <= user_time[i].EndDate + 24 * 60 * 60) //先判断是否在指定日期
                        if(nowIsInDate(&user_time[i], timestamp))
                        {
                            for (int loop = 0; loop < (sizeof(user_time[i].WeekDays)); loop++)
                            {
                                if(user_time[i].WeekDays[loop] != 0)
                                break;
                                Day_week_flag =  1;  //按日期
                            }
                            if(!Day_week_flag) //按星期
                            {                            
                                if(nowIsInWeekDay(&user_time[i], time.tm_wday) && nowIsInTime(&user_time[i], time))
                                    Open_Instruction_flag = 3;
                                
                                if(Open_Instruction_flag)
                                {
                                    break;
                                }
                            }
                            else
                            {      
                                if(nowIsInTime(&user_time[i], time))
                                {
                                    Open_Instruction_flag = 3;   //常闭模式
                                    break;
                                }                              
                            }                                                                
                        }
                    }
                }
                if (user_time[i].PassageMode == 2) //常开
                {
                    #if (Time_Group_DEBUG)
                        UM_DEBUG("%s---->常开时间表。i:%d user_time[%d].TpgID:%d \r\n", __func__, i,i,user_time[i].TpgID);
                    #endif
                    if (user_time[i].TimeMode) //时间模式， 0：按日期  1：按星期
                    {
                        if(nowIsInWeekDay(&user_time[i], time.tm_wday) && nowIsInTime(&user_time[i], time))
                            Open_Instruction_flag = 1;
                        
                        if(Open_Instruction_flag)
                        {
                            break;
                        }                                
                    }
                    else //按日期比对
                    {
                        // if (timestamp >= user_time[i].StartDate && timestamp <= user_time[i].EndDate + 24 * 60 * 60) //先判断是否在指定日期
                        if(nowIsInDate(&user_time[i], timestamp))
                        {
                            for (int loop = 0; loop < (sizeof(user_time[i].WeekDays)); loop++)
                            {
                                if(user_time[i].WeekDays[loop] != 0)
                                break;
                                Day_week_flag =  1;  //按日期
                            }
                            if(!Day_week_flag) //按星期
                            {
                                if(nowIsInWeekDay(&user_time[i], time.tm_wday) && nowIsInTime(&user_time[i], time))
                                    Open_Instruction_flag = 1;
                                
                                if(Open_Instruction_flag)
                                {
                                    break;
                                }
                            }
                            else
                            {
                                if(nowIsInTime(&user_time[i], time))
                                {
                                    Open_Instruction_flag = 1;   //常开模式
                                    break;
                                }
                            }
                        }                       
                    }
                }    
            }
            #else
                Open_Instruction_flag = find_time_strategy_nonc(count, user_time, timestamp, time);//查找符合条件的通行时间组
            #endif
        }
    }
    else
    {
        // 没找到适用于设备的常开时间段 故按正常模式走
        UM_DEBUG("No normally open time period.\r\n");
    }
    Real_Time_count = Real_Time_detection/10; 
    if(((60 - time.tm_sec) - Real_Time_count >  2) || (Real_Time_count - (60 - time.tm_sec) > 2))
        Real_Time_count = 60 - time.tm_sec;    //更新实时检测时间计数
    Real_Time_detection = Real_Time_count*10;
    
    #if (Time_Group_DEBUG)
    UM_DEBUG("%s------> Real_Time_count: %d,Real_Time_detection:%d\r\n", __func__, Real_Time_count,Real_Time_detection);
    UM_DEBUG("%s------> Open_Instruction_flag: %d\r\n", __func__, Open_Instruction_flag);
    UM_DEBUG("%s------> db_dev_info_get()->normally_op_or_cl: %d\r\n", __func__, db_dev_info_get()->normally_op_or_cl);
    #endif
    if(db_dev_info_get()->normally_op_or_cl == Emergency_close_Instruction) //紧急常闭模式下，不更新该状态值
    {
        Mode_Led_lock(Emergency_close_Instruction);
    }
    else if(db_dev_info_get()->normally_op_or_cl == Emergency_open_Instruction)
    {
       Mode_Led_lock(Open_Instruction); 
    }
    else{
        if(Open_Instruction_flag == 1)// 时间组 常开模式
        {
            db_dev_info_get()->normally_op_or_cl = Open_Instruction;
            Mode_Led_lock(Open_Instruction);
        }
        else if(Open_Instruction_flag == 3)//时间组 常闭模式
        {
            db_dev_info_get()->normally_op_or_cl = Close_Instruction;
            Mode_Led_lock(Emergency_close_Instruction);
        }
        else
        {
            if(db_dev_info_get()->normally_op_or_cl == Open_Instruction)//通行时间组中没有常开常闭时间组，修改状态并关锁
                Mode_Led_lock(NONE_Instruction);
            
            db_dev_info_get()->normally_op_or_cl = Normal_Instruction;
            // if(!bAn_oPen)
                // Mode_Led_lock(Normal_Instruction);
        }
        // printf("Open_Instruction_flag_last:%d, Open_Instruction_flag:%d\r\n", Open_Instruction_flag_last,Open_Instruction_flag);
        if(g_status->normally_op_or_cl_last != db_dev_info_get()->normally_op_or_cl)
        {
            // printf("g_status->normally_op_or_cl:%d, normally_op_or_cl:%d\r\n", g_status->normally_op_or_cl_last,db_dev_info_get()->normally_op_or_cl);
            g_status->normally_op_or_cl_last = db_dev_info_get()->normally_op_or_cl;
            #if (ENABLE_NV_SAVE_CONFIGINFO)
                tinysyscfg_savecfg(&g_syscfg);
            #endif
        }
        if(Open_Instruction_flag_last != Open_Instruction_flag)
        {
            Open_Instruction_flag_last = Open_Instruction_flag;
            #if (ENABLE_NV_SAVE_CONFIGINFO)
                tinysyscfg_savecfg(&g_syscfg);
            #endif
        }   
    } 
    #else
    UM_DEBUG("%s-----> NOT RTC.\n", __func__);
    #endif   
}    
// #define Real_Time_flag                 BIT0   //实时检测设备 常开时间段标志
static osEventFlagsId_t Real_Time_event_group = NULL;
void real_time_create_queue(void)
{
    Real_Time_event_group = osEventFlagsNew(NULL);
    if(Real_Time_event_group != NULL)
        UM_DEBUG("%s-----> osEventFlagsNew is ok.\n", __func__);
}
void Real_time_event(bool mode)
{
    if(mode)
        osEventFlagsSet(Real_Time_event_group, 0x1);
    else
        osEventFlagsClear(Real_Time_event_group, 0x1);
}
uint32_t Real_time_event_wait(void)
{
    uint32_t flags = (uint32_t)osEventFlagsWait(Real_Time_event_group, 0x1, osFlagsWaitAny, 5);
    return flags;
}
    #endif
#endif
#endif

