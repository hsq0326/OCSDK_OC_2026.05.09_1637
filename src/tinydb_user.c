#include "tinydb_user.h"
#include "db.h"
#include "device_config.h"
#include "tinysyscfg.h"
#include "file_clock.h"

#include "um_log.h"
#include "um_sys.h"
#include "um_os.h"

#include "cJSON.h"
#include "um_file.h"

#if (USER_DB_ENABLE)
    #if (ENABLE_SPIFFS_TABLE)
    #define DEFAULT_USERDB_WR_FILENAME "/spiffs/users.db"
    #elif (ENABLE_LITTLEFS_TABLE)
    #define DEFAULT_USERDB_WR_FILENAME "/littlefs/users.db"
    #endif
static int s_usersfile = -1;
extern uint32_t g_user_count;

static void s_usersfile_close(void)
{
    um_fs_close(s_usersfile);
    s_usersfile =  -1; 
    return;
}

cache_buf_t *users;
db_user_t *users_buf;
/**************************************************************************************
* FunctionName   : db_find_user_byuserid()
* Description    : 循环遍历查找users中相应的user_id，并返回user数据
* EntryParameter : id:user_id, user:返回查找到的user_data, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:查找成功、非0:查找失败
**************************************************************************************/
int32_t db_find_user_byuserid(uint32_t id, db_user_t *user, cache_buf_t *cachebuf, int filefd)
{
    #if (ENABLE_FILES_NOCACHE)
     unused(cachebuf);
    #endif
    int ret_status = -1;
    do
    {
        #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            {
                #if (ENABLE_FILES_NOCACHE)
                if (filefd < 0 || NULL == user)
                #else
                if (NULL == cachebuf || filefd < 0 || NULL == user)
                #endif
                {
                    UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);    
                    break;
                }
                if (id < 1)
                {
                    UM_DEBUG("%s-----id number input error.  L----%d\r\n", __func__,__LINE__); 
                    ret_status = -1;
                    break;
                }
            }
        #else
            if (NULL == user || filefd < 0)
            {
                #if (DEBUG)
                UM_DEBUG("Param error\r\n");
                #endif
                break;
            }
            if (id < 1)
            {
                #if (DEBUG)
                UM_DEBUG("id number input error\r\n");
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
            #if (!ENABLE_FILES_NOCACHE)
            uint32_t offset = 0;
            #endif
            #if(FILE_DEBUG)
                UM_DEBUG("db_find_user_byuserid id is %u \r\n", id);
            #endif
            for (int i = 0; i < db_dev_info_get()->max_count; i++)
            {
            #if (ENABLE_FILES_NOCACHE)
                int readSize = um_fs_read(filefd, user, sizeof(db_user_t));
                if(readSize < 1)
                {
                    UM_DEBUG("%s-----fread users.db end.i is %d. L-----%d\r\n",__func__,i,__LINE__);
                    break;
                }
                
                if(user->user_id == id)
                {
                    #if (FILE_DEBUG)
                        UM_DEBUG("%s-------->i:[%d].user_buf.user_id is %u \r\n", __func__,i, user->user_id);
                    #endif
                    ret_status = 0;
                    break;
                }
            #else
                #if(FILE_DEBUG)
                    UM_DEBUG("cachebuf[%d].m_pair.m_key is %u \r\n", i, cachebuf[i].m_pair.m_key);
                #endif
                if ((cachebuf[i].m_pair.m_key == id) && (id != 0))
                {
                    #if 0//(FILE_DEBUG)
                        UM_DEBUG("%s-------->cachebuf[%d].m_pair.m_key is %u. L------%d\r\n", __func__,i, cachebuf[i].m_pair.m_key, __LINE__);
                    #endif

                    offset = cachebuf[i].m_pair.m_offset;
                    #if (DEBUG)
                        UM_DEBUG("db_find_user_byuserid i is %d, id is %u \r\n", i, id);
                        UM_DEBUG("db_find_user_byuserid offset is %d\n", offset);
                    #endif
                    ret_status = 0;
                    break;
                }
            #endif
            }
            if (ret_status < 0) //未找到用户
            {
                return ret_status;
            }
            #if 0//(FILE_DEBUG)
                UM_DEBUG("%s-------->cachebuf[i].m_pair.m_key is %u. L------%d\r\n", __func__, id, __LINE__);
                UM_DEBUG("db_find_user_byuserid offset is %d,L------%d\n", offset,__LINE__);
            #endif
            #if (!ENABLE_FILES_NOCACHE)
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
                    #if (FILE_WR_TIME)
                        gettimeofday(&timeStart3, NULL);
                    #endif
                    int readSize = um_fs_read(filefd, user, sizeof(db_user_t));
                    #if (DEBUG)
                    for(int i=0;i<8;i++)
                    {
                        UM_DEBUG("%s-------- user->TpgID[%d]:%d\r\n",__func__, i, user->TpgID[i]);
                    }
                    #endif

                #if (FILE_WR_TIME)
                        gettimeofday(&timeEnd3, NULL);
                        runTime = (timeEnd3.tv_sec - timeStart3.tv_sec) + (double)(timeEnd3.tv_usec - timeStart3.tv_usec) / 1000000;
                    #if (DEBUG)
                            UM_DEBUG("read runTime is %lf s\n\n", runTime);
                    #endif
                #endif
                if (readSize < 1)
                {
                    #if (DEBUG)
                        UM_DEBUG("db_find_user_byuserid: readSize: %d\r\n", readSize);
                        UM_DEBUG("111111user_id:%u\n", id);                       
                        UM_DEBUG("m_start_time:%u\n", user->m_start_time);
                        UM_DEBUG("m_stop_time:%u\n", user->m_stop_time); 
                    #else
                        UM_DEBUG("%s-----offset:%u.  L----%d\r\n", __func__,offset,__LINE__);
                        UM_DEBUG("%s-----fread user.db failed.  L----%d\r\n", __func__,__LINE__); 
                    #endif               
                    ret_status = -1;
                }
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
/**************************************************************************************
* FunctionName   : db_find_user()
* Description    : 查找users中与参数id相对应的userdata，并返回结果
* EntryParameter : id:user_id, user: user_data, cachebuf:用户表索引users
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
bool db_find_user(uint32_t id, db_user_t *user, cache_buf_t *cachebuf)
{
    int32_t ret = ERROR_DB;
    if (!file_clock()) {
        return false;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_RB);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        // errNum = errno;
        // printf("%s---- errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return true;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#endif
    ret = db_find_user_byuserid(id, user, cachebuf, s_usersfile);
    s_usersfile_close();
    file_unclock();
    if (ret != ERROR_OK)
        return false;
    else
        return true;
}
/**************************************************************************************
* FunctionName   : db_find_user_password()
* Description    : 循环遍历查找users中相应的按键密码，并返回user数据
* EntryParameter : id:card_no, card:返回查找到的card_data, cachebuf:用户索引表， 
* ReturnValue    : 0:查找成功、非0:查找失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
int32_t db_find_user_password(uint32_t id, db_user_t *user, cache_buf_t *cachebuf, int filefd)
#else
int32_t db_find_user_password(uint32_t id, db_user_t *user, cache_buf_t *cachebuf)
#endif
{
    #if (ENABLE_FILES_NOCACHE) 
    unused(cachebuf);
    #endif
    int ret_status = -1;
    #if ENABLE_CACHE_COUNT
    uint16_t passsword_count =  g_status->phone_count;
    #else
    uint16_t passsword_count =  db_dev_info_get()->phone_count;
    #endif
    do
    {
    #if (ENABLE_FILES_NOCACHE)   
        if (0 > filefd || NULL == user)
    #else 
        if (NULL == cachebuf || NULL == user)
    #endif
        {
            UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__); 
            break;
        }
        if (id < 1)
        {
            UM_DEBUG("%s-----id(%u) number input error.  L----%d\r\n", __func__,id,__LINE__); 
            ret_status = -1;
            break;
        }
        
        for (int i = 0; i < passsword_count; i++)
        {
        #if (ENABLE_FILES_NOCACHE)
            int readSize = um_fs_read(filefd, user, sizeof(db_user_t));
            if(readSize < 1)
            {
                UM_DEBUG("%s-----fread users.db end.i is %d. L-----%d\r\n",__func__,i,__LINE__);
                break;
            }
            
            if(user->password == id)
            {
                #if (FILE_DEBUG)
                    UM_DEBUG("%s-------->i:[%d].user_buf.user_id is %u \r\n", __func__,i, user->password);
                #endif
                ret_status = 0;
                break;
            }
        #else
            if ((cachebuf[i].m_pair.password_key == id) && (id != 0))
            {
                user->user_id = cachebuf[i].m_pair.m_key;
                #if (DEBUG)
                    UM_DEBUG("i is %d, id is %u \r\n", i, id);
                    UM_DEBUG("offset is %d\n", offset);
                #endif
                ret_status = 0;
                break;
            }
        #endif
        }
        if (ret_status < 0) //未找到密码
        {
            #if (DEBUG)
                UM_DEBUG("%s, ret_status:%d \r\n", __func__, ret_status);
            #endif
            return ret_status;
        }
       
    } while (0);

    return ret_status;
}
/**************************************************************************************
* FunctionName   : db_find_password()
* Description    : 查找用户中与参数 password_number 相对应的 password ，并返回结果
* EntryParameter : password_number:password_number, password: password, cachebuf:用户索引
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
bool db_find_password(uint32_t password_number, db_user_t *user, cache_buf_t *cachebuf)
{
    int32_t ret = ERROR_OK;
#if (ENABLE_FILES_NOCACHE)
    if (!file_clock()) {
        return false;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_RB);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        errNum = errno;
        UM_DEBUG("%s---- errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return false;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#endif
    ret = db_find_user_password(password_number, user, cachebuf, s_usersfile);
    s_usersfile_close();
    file_unclock();
#else
    ret = db_find_user_password(password_number, user, cachebuf);
#endif
    if (ret != ERROR_OK)
        return false;
    else
        return true;
}

/**************************************************************************************
* FunctionName   : db_user_serial()
* Description    : 循环遍历新增/删除user_data至users中，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
static COMM_RET db_user_serial(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(netorder);
    unused(id);
    unused(cachebuf);
    COMM_RET ret_status = ERROR_OK;
    bool modify = false;
    db_user_t user;
    db_user_t user_tmp;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (filefd < 0 || NULL == user_data || (size < 1))
            {
#if (DEBUG)
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
#endif
                break;
            }
        }
#else
        if (NULL == user_data || filefd < 0)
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
                if(g_status->phone_count >= db_dev_info_get()->max_count)
                #else
                if (db_dev_info_get()->phone_count >= db_dev_info_get()->max_count)
                #endif
                {
                    #if(FILE_DEBUG)
                        printf("The number has reached\n");
                    #endif
                    ret_status = ERROR_MAX_COUNT;
                    break;
                }
            }
            else
        #else
            if(!add)
        #endif
            {
                #if (ENABLE_CACHE_COUNT)
                if (0 >= g_status->phone_count)
                #else
                if (0 >= db_dev_info_get()->phone_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }
            memcpy(&user, &user_data[loop], sizeof(db_user_t));

            #if (TINYDB_USER_DEBUG)
                UM_DEBUG(" user.user_id is %u\n", user.user_id);
            #endif
            if (add)
            {
                if ((user.user_id >= CARD_BE_VAILD)  || (user.user_id == CARD_BE_DELETE))
                {
#if (DEBUG)
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
#endif
                    continue;
                }
            }
            else
            {
                if ((user.user_id >= CARD_BE_VAILD) || (user.user_id == CARD_BE_DELETE))
                {
#if (DEBUG)
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
#endif                  
                    continue;
                }
            }
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            uint32_t offset = 0;
            uint32_t offset_tmp = 0;
            db_user_t user_cachedata;
            for (int i = 0; i < db_dev_info_get()->max_count; i++)
            {
                int readSize = um_fs_read(filefd, &user_cachedata, sizeof(db_user_t));
                if(readSize < 0)
                {
                    #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("%s-----fread user.db end.i is %d.L-----%d\r\n",__func__,i,__LINE__);
                    #endif
                    offset = (um_fs_seek(filefd,0,UM_FS_SEEK_CUR)- sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                    break;
                }
                offset = (um_fs_seek(filefd,0,UM_FS_SEEK_CUR)- sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                if(add)
                {
                    if ((user_cachedata.user_id == CARD_BE_DELETE) || (user_cachedata.user_id == CARD_BE_VAILD))
                    {
                        offset_tmp = offset;
                        #if (DEBUG)
                        UM_DEBUG("%s------i is %d.user_cachedata.user_id is null,offset_tmp:%u L------%d\r\n",__func__,i,offset_tmp,__LINE__);
                        #endif
                    }
                }
                
            #if (DEBUG)
                UM_DEBUG("db_user_serial offset is %d,L----->%d\n", offset, __LINE__);
                UM_DEBUG("%s----user_cachedata.user_id:%u, user.user_id:%u,L----->%d\r\n", __func__, user_cachedata.user_id, user.user_id, __LINE__);
            #endif
                if ((user_cachedata.user_id == user.user_id) && (user.user_id != 0)) //用户已存在
                {
                    UM_DEBUG("The user already exists***************************\n");
                    UM_DEBUG("db_user_serial offset is %d\n", offset);
                    if (!add) //删除
                    {
                        #if (DEBUG)
                            UM_DEBUG(" %s:  i is %d\n", __func__, i);
                            UM_DEBUG(" %s:  offset is %d\n", __func__, offset);
                        #endif
                        
                        um_fs_seek(filefd, offset, SEEK_SET);
                        memset(&user_tmp, 0x0, sizeof(db_user_t));
                        #if (DEBUG)
                            UM_DEBUG("user_tmp.user_id:%u\n", user_tmp.user_id);
                            UM_DEBUG("user_tmp.m_start_time:%u\n", user_tmp.m_start_time);
                            UM_DEBUG("user_tmp.m_stop_time:%u\n", user_tmp.m_stop_time);
                            UM_DEBUG("user_tmp.disable:%u\n", user_tmp.disable);
                        #endif
                        int user_size = um_fs_write(filefd, &user_tmp, sizeof(db_user_t));
                        if (user_size < 0)
                        {
                            #if (DEBUG)
                                UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            g_status->phone_count--;
                            // db_dev_info_get()->phone_count--;
                            ret_status = ERROR_OK;
                        }
                        modify = true;
                    }
                    else //添加则修改用户id的信息
                    {
                        #if (DEBUG)
                            UM_DEBUG("update users data.\r\n");
                        #endif
                        memcpy(user.TpgID, user_cachedata.TpgID, 7);
                        um_fs_seek(filefd, offset, SEEK_SET);
                        int user_size = um_fs_write(filefd, &user, sizeof(db_user_t));
                        if (user_size < 0)
                        {
                            #if (TINYDB_USER_DEBUG)
                                UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            modify = true;
                            ret_status = ERROR_OK;
                        }
                    }
                    break;
                }
                else 
                    modify = false;
            }
            if (add && (!modify)) //用户不存在
            {
                if (add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if(g_status->phone_count >= db_dev_info_get()->max_count)
                    #else
                    if (db_dev_info_get()->phone_count >= db_dev_info_get()->max_count)
                    #endif
                    {
                        #if(FILE_DEBUG)
                            UM_DEBUG("The number has reached\n");
                        #endif
                        ret_status = ERROR_MAX_COUNT;
                        break;
                    }
                }
                if(offset_tmp >= sizeof(db_table_t))
                    offset = offset_tmp;
                else
                    offset += sizeof(db_user_t);
                #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("add a new user. offset is %d.L----->%d\n", offset, __LINE__);
                #endif
                um_fs_seek(filefd, offset, SEEK_SET);
                g_status->phone_count++;
                // db_dev_info_get()->phone_count++;
                int user_size = um_fs_write(filefd, &user, sizeof(db_user_t));
                if (user_size < 0)
                {
                #if (TINYDB_USER_DEBUG)
                    UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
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
            memset(&user, 0x0, sizeof(db_user_t));
        }
#endif
        // fflush(filefd);
        // fsync(fileno(filefd));
    } while (0);
    return ret_status;
}
#else
static COMM_RET db_user_serial(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(netorder);
    unused(id);
    COMM_RET ret_status = ERROR_OK;
    // bool modify = false;
    db_user_t user;
    db_user_t user_tmp;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (NULL == cachebuf || filefd < 0 || NULL == user_data || (size < 1))
            {
#if (DEBUG)
                UM_DEBUG("%s-----Param error.  L----%d\r\n", __func__,__LINE__);
#endif
                break;
            }
        }
#else
        if (NULL == user_data || filefd < 0)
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
            if(!add)
            {
                #if (ENABLE_CACHE_COUNT)
                if (0 >= g_status->phone_count)
                #else
                if (0 >= db_dev_info_get()->phone_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }
            memcpy(&user, &user_data[loop], sizeof(db_user_t));
            #if (DEBUG)
                UM_DEBUG(" user.user_id is %u\n", user.user_id);
            #endif
            if (add)
            {
                if ((user.user_id >= CARD_BE_VAILD) ||  (user.user_id == CARD_BE_DELETE) )
                {
#if (DEBUG)
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
#endif
                    continue;
                }
            }
            else
            {
                if ((user.user_id >= CARD_BE_VAILD) ||  (user.user_id == CARD_BE_DELETE) )
                {
#if (DEBUG)
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
#endif                  
                    continue;
                }
            }
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            uint32_t offset = 0;
            for (int i = 0; i < db_dev_info_get()->max_count; i++)
            {
                offset = cachebuf[i].m_pair.m_offset;
                if ((cachebuf[i].m_pair.m_key == user.user_id) && (user.user_id != 0)) //用户已存在
                {
                    // UM_DEBUG("The user already exists***************************\n");
                    // UM_DEBUG("db_user_serial offset is %d\n", offset);
                    if (!add) //删除
                    {
                        #if (DEBUG)
                            UM_DEBUG(" %s:  i is %d\n", __func__, i);
                            UM_DEBUG(" %s:  offset is %d\n", __func__, offset);
                        #endif
                        memset(&cachebuf[i], 0, sizeof(cache_buf_t));
                        g_status->phone_count--;
                        // db_dev_info_get()->phone_count--;
                        um_fs_seek(filefd, offset, UM_FS_SEEK_SET);
                        memset(&user_tmp, 0, sizeof(db_user_t));
                        #if (DEBUG)
                            UM_DEBUG("user_tmp.user_id:%u\n", user_tmp.user_id);
                            UM_DEBUG("user_tmp.m_start_time:%u\n", user_tmp.m_start_time);
                            UM_DEBUG("user_tmp.m_stop_time:%u\n", user_tmp.m_stop_time);
                            UM_DEBUG("user_tmp.disable:%u\n", user_tmp.disable);
                        #endif
                        int user_size = um_fs_write(filefd, &user_tmp, sizeof(db_user_t));
                        // UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                        if (user_size < 1)
                        {
                            #if (DEBUG)
                                UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            ret_status = -1;
                        }
                        else
                        {
                            ret_status = 1;
                        }
                    }
                    else //添加则修改用户id的信息
                    {
                        #if (DEBUG)
                            UM_DEBUG("update users data.\r\n");
                        #endif
                        um_fs_seek(filefd, offset, UM_FS_SEEK_SET);
                        int readSize = um_fs_read(filefd, &user_tmp, sizeof(db_user_t));
                        if(readSize < 1)
                        {
                            #if DEBUG
                                UM_DEBUG("%s-----fread user.db  failed.readSize is %d  L----%d\r\n", __func__,readSize,__LINE__);
                            #endif
                        }
                        memcpy(user.TpgID, user_tmp.TpgID, 7);
                        // user_tmp.m_start_time = user.m_start_time;
                        // user_tmp.m_stop_time = user.m_stop_time;

                        #if (0)// (DEBUG)
                        UM_DEBUG("user_tmp.user_id:%u\n", user_tmp.user_id);
                        UM_DEBUG("user_tmp.m_start_time:%u\n", user_tmp.m_start_time);
                        UM_DEBUG("user_tmp.m_stop_time:%u\n", user_tmp.m_stop_time);
                        UM_DEBUG("user_tmp.disable:%u\n", user_tmp.disable);
                        UM_DEBUG("user.user_id:%u\n", user.user_id);
                        UM_DEBUG("user.m_start_time:%u\n", user.m_start_time);
                        UM_DEBUG("user.m_stop_time:%u\n", user.m_stop_time);
                        UM_DEBUG("user.disable:%u\n", user.disable);
                        #endif
                        cachebuf[i].m_pair.password_key = user.password;
                        um_fs_seek(filefd, offset, UM_FS_SEEK_SET);
                        int user_size = um_fs_write(filefd, &user, sizeof(db_user_t));
                        // UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                        if (user_size < 1)
                        {
                            #if (DEBUG)
                                UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
                            #endif
                            ret_status = -1;
                        }
                        else
                        {
                            ret_status = 1;
                        }
                    }
                    break;
                }
            }
            if (ret_status == 0) //用户不存在
            {
                #if (FILE_DEBUG)
                    UM_DEBUG("add a new user\n");
                #endif
                if (add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if(g_status->phone_count >= db_dev_info_get()->max_count)
                    #else
                    if (db_dev_info_get()->phone_count >= db_dev_info_get()->max_count)
                    #endif
                    {
                        #if (FILE_DEBUG)
                            UM_DEBUG("The user data table is full\n");
                        #endif
                        ret_status = ERROR_MAX_COUNT;
                        break;
                    }
                }
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    if ((cachebuf[i].m_pair.m_key == PHONE_BE_DELETE) || (cachebuf[i].m_pair.m_key == PHONE_BE_VAILD))
                    {
                        #if (ENABLE_CHECK_TABLE_HEADER)
                        offset = (i) * sizeof(db_user_t) + sizeof(db_table_t); 
                        #else
                        offset = (i) * sizeof(db_user_t); //cachebuf[i].m_pair.m_offset;
                        #endif
                        #if (FILE_DEBUG)
                            UM_DEBUG("db_user_serial offset = %u, i= %d\r\n",offset,i);
                        #endif
                        cachebuf[i].m_pair.m_key = user.user_id;
                        cachebuf[i].m_pair.password_key = user.password;
                        cachebuf[i].m_pair.m_offset = offset;
                        // cachebuf[i].m_count = i;
                        g_status->phone_count++;
                        // db_dev_info_get()->phone_count++;
                        um_fs_seek(filefd, offset, SEEK_SET);
                        #if (DEBUG)
                        UM_DEBUG("%s-----> user.user_id:%u\n", __func__, user.user_id);
                        UM_DEBUG("%s-----> user.m_start_time:%u\n", __func__, user.m_start_time);
                        UM_DEBUG("%s-----> user.m_stop_time:%u\n", __func__, user.m_stop_time);
                        UM_DEBUG("%s-----> user.disable:%u\n", __func__, user.disable);
                        #endif
                        int user_size = um_fs_write(filefd, &user, sizeof(db_user_t));
                        if (user_size < 1)
                        {
#if (DEBUG)
                            UM_DEBUG("%s-----fwrite user.db  failed.user_size is %d  L----%d\r\n", __func__,user_size,__LINE__);
#endif
                            ret_status = -1;
                        }
                        else
                        {
                            ret_status = 1;
                        }
                        break;
                    }
                }
            }
            memset(&user, 0, sizeof(db_user_t));
        }
#endif
        // fflush(filefd);
        // fsync(fileno(filefd));
    } while (0);
    return ret_status;
}
#endif
/**************************************************************************************
* FunctionName   : db_add_user()
* Description    : 新增user_data至users中，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_add_user(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf)
{
#if (FILE_WR_TIME)
    double runTime = 0;
    struct timeval timeStart, timeEnd;
    gettimeofday(&timeStart, NULL);
#endif
    COMM_RET ret = ERROR_DB;
    if (!file_clock()) {
        return ret;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null!s_usersfile:%d L---%u\r\n",s_usersfile,__LINE__);
        s_usersfile_close();
    } 
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        UM_DEBUG("%s---- open file users.db error! errNum:%d, reason:%s [L]---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#else
    um_fs_seek(s_usersfile, 0, SEEK_SET);
#endif
    ret = db_user_serial(add, netorder, id, user_data, size, cachebuf, s_usersfile);
#if 1//(DEBUG)
    UM_DEBUG("%s: ret is %d, g_status->phone_count:%d\r\n", __func__, ret, g_status->phone_count);
#endif
    s_usersfile_close();
    file_unclock();
#if (FILE_WR_TIME)
    //计算运行时间
    gettimeofday(&timeEnd, NULL);
    runTime = (timeEnd.tv_sec - timeStart.tv_sec) + (double)(timeEnd.tv_usec - timeStart.tv_usec) / 1000000;
    UM_DEBUG("runTime is %lf s\n\n", runTime);
#endif
    return ret;
}
/**************************************************************************************
* FunctionName   : db_del_user()
* Description    : 删除users中的user_data，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_user(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
    if (!file_clock()) {
        return ret;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usersfile < 0)
    {
        #if (TINYDB_USER_DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#else
    um_fs_seek(s_usersfile, 0, SEEK_SET);
#endif
    ret = db_user_serial(add, netorder, id, user_data, size, cachebuf, s_usersfile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_usersfile_close();
    file_unclock();
    return ret;
}

/**************************************************************************************
* FunctionName   : db_del_Alluser_data()
* Description    : 删除users中的user_data，并返回结果
* EntryParameter :  
                   cachebuf:用户索引表
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_Alluser_data(cache_buf_t *cachebuf)
{  
#if (ENABLE_FILES_NOCACHE)
    unused(cachebuf);
#endif
    // int errNum = 0;
    if (!file_clock()) {
        return ERROR_DB;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WB);
    if(s_usersfile < 0)
    {
        #if (TINYDB_USER_DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file users.db error!  L---%d\r\n",__func__,__LINE__);
        #endif
        int ret = um_fs_delete(DEFAULT_USERDB_WR_FILENAME);
        if(ret != 0)
        {
            #if (TINYDB_USER_DEBUG)
            // errNum = errno;
            // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- um_fs_delete file users.db error! L---%d\r\n",__func__,__LINE__);
            #endif
            file_unclock();
            return ERROR_DB;
        }
        else
        {
            UM_DEBUG("%s---- um_fs_delete file users.db success! L----%d\r\n",__func__, __LINE__);
            s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WB);
            if(s_usersfile < 0)
            {
                #if (TINYDB_USER_DEBUG)
                // errNum = errno;
                // UM_DEBUG("%s---- errNum:%d, reason:%s L---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- open file users.db error! L---%d\r\n",__func__,__LINE__);
                #endif
                file_unclock();
                return ERROR_DB;
            }
        }
    }  
    // db_dev_info_get()->phone_count = 0;
    g_status->phone_count = 0;
#if (!ENABLE_FILES_NOCACHE)
    #if (CARDS_CACHE_INDEX)
        if(cachebuf)
            memset(cachebuf, 0, USERS_MAX * sizeof(cache_buf_t));
    #else
        if(cachebuf)
            memset(cachebuf, 0, USERS_MAX * sizeof(db_user_t));
    #endif
#endif
#if (ENABLE_CHECK_TABLE_HEADER)  
    init_table_header(s_usersfile, DEFAULT_USERDB_WR_FILENAME, sizeof(DEFAULT_USERDB_WR_FILENAME), sizeof(db_user_t), false);
#endif    
    s_usersfile_close();
    file_unclock();
    return ERROR_OK;
}

/**************************************************************************************
* FunctionName   : db_user_time_passage_group()
* Description    : 循环遍历新增/删除user_data至users中，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
static COMM_RET db_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(cachebuf);
    unused(id);
    unused(netorder);
    COMM_RET ret_status = 0;
    // bool modify = false;
    // uint8_t cnt = 0;
    db_user_t user;
    db_user_t user_data_tmp;
    int tpgid_exist_flag = 0;
    // uint32_t userdata_offset[8];
    do
    {
        #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            {
                if (0 > filefd || NULL == user_data || (size < 1))
                {
                    UM_DEBUG("%s-----Param error.size is %d  L----%d\r\n", __func__,size,__LINE__);
                    break;
                }
            }
        #else
            if (NULL == user_data || filefd == NULL)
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
        #if 0   //时间策略关联表不需要判断用户表是否已满
            if (add) 
            {
                #if(ENABLE_CACHE_COUNT)
                if (g_status->phone_count >= db_dev_info_get()->max_count)
                #else
                if (db_dev_info_get()->phone_count >= db_dev_info_get()->max_count)
                #endif
                {
                    ret_status = ERROR_MAX_COUNT;
                    break;
                }
            }
            else
        #endif
            if(!add)
            {
                #if(ENABLE_CACHE_COUNT)
                if (0 >= g_status->phone_count)
                #else
                if (0 >= db_dev_info_get()->phone_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }
            memcpy(&user, &user_data[loop], sizeof(db_user_t));
            #if (Time_Group_DEBUG)
                UM_DEBUG("%s-----> user.user_id is %u.L-----%d\n", __func__,user.user_id,__LINE__);
            #endif
            if (add)
            {
                if ((user.user_id >= CARD_BE_VAILD)  || (user.user_id == CARD_BE_DELETE))
                {
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
                    continue;
                }
            }
            else
            {
                if ((user.user_id >= CARD_BE_VAILD) || (user.user_id == CARD_BE_DELETE))
                {
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);               
                    continue;
                }
            }
            #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
                uint32_t offset = 0;
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    int readSize = um_fs_read(filefd, &user_data_tmp, sizeof(db_user_t));
                    if(readSize < 1)
                    {
                        UM_DEBUG("%s-----fread user.db end.i is %d.L-----%d\r\n",__func__,i,__LINE__);
                        offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                        break;
                    }
                    offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                #if (DEBUG)
                    UM_DEBUG("db_user_time_passage_group offset is %d,L----->%d\n", offset, __LINE__);
                #endif
                    if ((user_data_tmp.user_id == user.user_id) && (user.user_id != 0)) //已存在
                    {                        
                        if (add)//添加用户策略ID
                        {
                            for(int i = 0; i < USER_TIMES_MAX; i++)
                            {
                                if(user_data_tmp.TpgID[i] == user.TpgID[0] || user.TpgID[0] == 0)
                                {
                                    #if (DEBUG)
                                    UM_DEBUG("1user_data_tmp.TpgID[%d]:%u\n", i, user_data_tmp.TpgID[i]);
                                    UM_DEBUG("1user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                                    UM_DEBUG("Strategy ID already exists\n");//策略ID已存在
                                    #endif
                                    tpgid_exist_flag = 1;
                                    break;
                                }
                            }
                            if(tpgid_exist_flag)
                                continue;
                            int index = seek_TPDID_index(user_data_tmp.TpgID);
                            if (index < 7)
                            {
                                #if (DEBUG)
                                    UM_DEBUG("%s------->Modify the corresponding index strategy ID. index: %d\r\n", __func__,index);//修改对应下标策略ID
                                    UM_DEBUG("%s------->user.TpgID[0]: %d\r\n",__func__, user.TpgID[0]);
                                #endif
                                user_data_tmp.TpgID[index] = user.TpgID[0];
                                
                            }
                            um_fs_seek(filefd, offset, SEEK_SET);
                            #if (DEBUG)
                            UM_DEBUG("user_data_tmp.TpgID[%d]:%u\n", index, user_data_tmp.TpgID[index]);
                            UM_DEBUG("user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                            UM_DEBUG("user_data_tmp.m_start_time:%u\n", user_data_tmp.m_start_time);
                            UM_DEBUG("user_data_tmp.m_stop_time:%u\n", user_data_tmp.m_stop_time);
                            UM_DEBUG("user_data_tmp.disable:%u\n", user_data_tmp.disable);
                            #endif
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(db_user_t));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = -1;
                            }
                        }
                        else//删除用户策略ID
                        {
                            #if(Time_Group_DEBUG)
                                UM_DEBUG("Delete the corresponding index policy ID\n");//删除对应下标策略ID
                            #endif
                            for(int index = 0; index < 8; index++)
                            {
                                if(user_data_tmp.TpgID[index] == user.TpgID[0])
                                {
                                    user_data_tmp.TpgID[index] = 0;
                                }
                            }
                            um_fs_seek(filefd, offset, SEEK_SET);
                            #if (DEBUG)
                            UM_DEBUG("user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                            UM_DEBUG("user_data_tmp.m_start_time:%u\n", user_data_tmp.m_start_time);
                            UM_DEBUG("user_data_tmp.m_stop_time:%u\n", user_data_tmp.m_stop_time);
                            UM_DEBUG("user_data_tmp.disable:%u\n", user_data_tmp.disable);
                            #endif
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(db_user_t));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = -1;
                            }
                        }
                        memset(&user_data_tmp, 0, sizeof(db_user_t));
                        break;
                    }
                }
                if (ret_status < 0) //未找到用户
                {
                    #if(Time_Group_DEBUG)
                        UM_DEBUG("User not found, do not process\n");//未找到用户，不处理
                    #endif
                    ret_status = 0;
                }
            #endif
        }
            
    } while (0);
    return ret_status;
}
#else
static COMM_RET db_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(netorder);
    unused(id);
    COMM_RET ret_status = ERROR_OK;
    // bool modify = false;
    // uint8_t cnt = 0;
    db_user_t user;
    db_user_t user_data_tmp;
    int tpgid_exist_flag = 0;
    // uint32_t userdata_offset[8];
    do
    {
        #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            {
                if (NULL == cachebuf || 0 > filefd || NULL == user_data || (size < 1))
                {
                    UM_DEBUG("%s-----Param error.size is %d  L----%d\r\n", __func__,size,__LINE__);
                    break;
                }
            }
        #else
            if (NULL == user_data || 0 > filefd)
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
        /*
            if (add)  //时间策略关联表不需要判断用户表是否已满
            {
                #if(ENABLE_CACHE_COUNT)
                if (g_status->phone_count >= db_dev_info_get()->max_count)
                #else
                if (db_dev_info_get()->phone_count >= db_dev_info_get()->max_count)
                #endif
                {
                    ret_status = ERROR_MAX_COUNT;
                    break;
                }
            }
            else
        */
            if(!add)
            {
                #if(ENABLE_CACHE_COUNT)
                if (0 >= g_status->phone_count)
                #else
                if (0 >= db_dev_info_get()->phone_count)
                #endif
                {
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }
            memcpy(&user, &user_data[loop], sizeof(db_user_t));
            #if (Time_Group_DEBUG)
                UM_DEBUG("%s-----> user.user_id is %u.L-----%d\n", __func__,user.user_id,__LINE__);
            #endif
            if (add)
            {
                if ((user.user_id >= CARD_BE_VAILD)  || (user.user_id == CARD_BE_DELETE))
                {
#if (DEBUG)
                    UM_DEBUG("user_id valid\n");
#else
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);
#endif
                    continue;
                }
            }
            else
            {
                if ((user.user_id >= CARD_BE_VAILD) || (user.user_id == CARD_BE_DELETE))
                {
                    UM_DEBUG("%s-----user_id valid, L----%d\r\n", __func__,__LINE__);    
                    continue;
                }
            }            
            #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
                uint32_t offset = 0;
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    offset = cachebuf[i].m_pair.m_offset;
                    if ((cachebuf[i].m_pair.m_key == user.user_id) && (user.user_id != 0)) //已存在
                    {                        
                        // db_find_user(user.user_id, &user_data_tmp, cachebuf);
                        #if (Time_Group_DEBUG)
                        int ret = db_find_user_byuserid(user.user_id, &user_data_tmp, cachebuf, filefd);
                        UM_DEBUG("db_find_user_byuserid----> ret:%d, L----%d\n", ret, __LINE__);
                        #else
                        db_find_user_byuserid(user.user_id, &user_data_tmp, cachebuf, filefd);
                        #endif
                        if (add)//添加用户策略ID
                        {
                            for(int i = 0; i < USER_TIMES_MAX; i++)
                            {
                                if(user_data_tmp.TpgID[i] == user.TpgID[0] || user.TpgID[0] == 0)
                                {
                                    #if (Time_Group_DEBUG)
                                    UM_DEBUG("1user_data_tmp.TpgID[%d]:%u\n", i, user_data_tmp.TpgID[i]);
                                    UM_DEBUG("1user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                                    UM_DEBUG("时间策略ID已存在\n");
                                    #endif
                                    tpgid_exist_flag = 1;
                                    break;
                                }
                            }
                            if(tpgid_exist_flag)
                                continue;
                            int index = seek_TPDID_index(user_data_tmp.TpgID);
                            if (index < 7)
                            {
                                #if (Time_Group_DEBUG)
                                    UM_DEBUG("%s------->修改对应下标策略ID. index: %d\r\n", __func__,index);
                                    UM_DEBUG("%s------->user.TpgID[0]: %d\r\n",__func__, user.TpgID[0]);
                                #endif
                                user_data_tmp.TpgID[index] = user.TpgID[0];  
                            }
                            um_fs_seek(filefd, offset, SEEK_SET);
                            #if (Time_Group_DEBUG)
                            UM_DEBUG("user_data_tmp.TpgID[%d]:%u\n", index, user_data_tmp.TpgID[index]);
                            UM_DEBUG("user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                            UM_DEBUG("user_data_tmp.m_start_time:%u\n", user_data_tmp.m_start_time);
                            UM_DEBUG("user_data_tmp.m_stop_time:%u\n", user_data_tmp.m_stop_time);
                            UM_DEBUG("user_data_tmp.disable:%u\n", user_data_tmp.disable);
                            #endif
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(user_data_tmp));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = ERROR_DB;
                            }
                        }
                        else//删除用户策略ID
                        {
                            #if(Time_Group_DEBUG)
                                UM_DEBUG("删除对应下标策略ID\n");
                            #endif
                            for(int index = 0; index < USER_TIMES_MAX; index++)
                            {
                                if(user_data_tmp.TpgID[index] == user.TpgID[0])
                                {
                                    user_data_tmp.TpgID[index] = 0;
                                }
                            }
                            um_fs_seek(filefd, offset, SEEK_SET);
                            #if (DEBUG)
                            UM_DEBUG("user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                            UM_DEBUG("user_data_tmp.m_start_time:%u\n", user_data_tmp.m_start_time);
                            UM_DEBUG("user_data_tmp.m_stop_time:%u\n", user_data_tmp.m_stop_time);
                            UM_DEBUG("user_data_tmp.disable:%u\n", user_data_tmp.disable);
                            #endif
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(user_data_tmp));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = ERROR_DB;
                            }
                        }
                        memset(&user_data_tmp, 0, sizeof(db_user_t));
                        break;
                    }
                }
                if (ret_status < 0) //未找到用户
                {
                    #if(Time_Group_DEBUG)
                        UM_DEBUG("未找到用户，不处理\n");
                    #endif
                    ret_status = ERROR_OK;
                }
            #endif
        }
            
    } while (0);
    return ret_status;
}
#endif
/**************************************************************************************
* FunctionName   : db_del_user_time_passage_group()  删除用户时间策略关联
* Description    : 删除users中的user_data，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表， filefd：文件流指针
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
    #if (DEBUG)
    int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s----errNum:%d, reason:%s [L]---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#endif   
    ret = db_user_time_passage_group(add, netorder, id, user_data, size, cachebuf, s_usersfile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_usersfile_close();
    file_unclock();
    return ret;
}
/**************************************************************************************
* FunctionName   : db_add_user_time_passage_group() 添加用户时间策略关联
* Description    : 新增用户关联时间策略表，并返回结果
* EntryParameter : add:true(新增)、false(删除),netorder：id:user_id, user_data:用户数据表, 
                   size:用户个数, cachebuf:用户索引表
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_add_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
#if (DEBUG)
    int errNum = 0;
#endif
   if (!file_clock()) {
        return ret;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s----- oerrNum:%d, reason:%s L---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#endif
    ret = db_user_time_passage_group(add, netorder, id, user_data, size, cachebuf, s_usersfile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_usersfile_close();
    file_unclock();
    return ret;
}

/**************************************************************************************
* FunctionName   : db_user_time_passage_group_t()
* Description    : 删除用户关联时间策略表，并返回结果
* EntryParameter : user_time_data:时间策略表ID tpgID 
                   size:时间策略ID个数, cachebuf:用户索引表
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
static COMM_RET db_user_time_passage_group_t(const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    unused(cachebuf);
    COMM_RET ret_status = ERROR_OK;
    // bool modify = false;
    // uint8_t cnt = 0;
    db_user_time_t user_time;
    db_user_t user_data_tmp;
    int tpgid_exist_flag = 0;
    // uint32_t userdata_offset[8];
    do
    {
        #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            {
                if (0 > filefd || NULL == user_time_data || (size < 1))
                {
                    UM_DEBUG("%s-----Param error.size is %d  L----%d\r\n", __func__,size,__LINE__);
                    break;
                }
            }
        #else
            if (NULL == user_time_data || 0 > filefd)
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
            memcpy(&user_time, &user_time_data[loop], sizeof(db_user_time_t));
            #if (Time_Group_DEBUG)
                UM_DEBUG("%s-----> user_time.TpgID is %u.L-----%d\n", __func__,user_time.TpgID,__LINE__);
            #endif
            if ((user_time.TpgID >= 0xff) ||  (user_time.TpgID == CARD_BE_DELETE) )
            {
                UM_DEBUG("%s-----TpgID valid, L----%d\r\n", __func__,__LINE__);                 
                continue;
            }
            #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
                uint32_t offset = 0;
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    int readSize = um_fs_read(filefd, &user_data_tmp, sizeof(db_user_t));
                    if(readSize < 1)
                    {
                        UM_DEBUG("%s-----fread user.db end.i is %d.L-----%d\r\n",__func__,i,__LINE__);
                        offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                        break;
                    }
                    offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_user_t));//(ftell(filefd) - sizeof(db_user_t));
                #if (Time_Group_DEBUG)
                    UM_DEBUG("db_user_time_passage_group_t offset is %d,L----->%d\n", offset, __LINE__);
                #endif
                    if (user_data_tmp.user_id != 0) //用户id存在
                    {                        
                        {
                            for(int i = 0; i < USER_TIMES_MAX; i++)
                            {
                                if((user_data_tmp.TpgID[i] == user_time.TpgID) && (user_time.TpgID != 0))
                                {
                                    #if (Time_Group_DEBUG)
                                    UM_DEBUG("1 user_data_tmp.TpgID[%d]:%u\n", i, user_data_tmp.TpgID[i]);
                                    UM_DEBUG("1 user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                                    UM_DEBUG("If the time strategy ID already exists, clear it.\n");//时间策略ID已存在,则清除该策略ID
                                    #endif
                                    user_data_tmp.TpgID[i] = 0;
                                    tpgid_exist_flag = 1;
                                    break;
                                }
                            }
                        }
                        
                        if(tpgid_exist_flag)
                        {
                            tpgid_exist_flag = 0;
                            um_fs_seek(filefd, offset, SEEK_SET);
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(db_user_t));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = ERROR_DB;
                            }
                        }                        
                        memset(&user_data_tmp, 0, sizeof(db_user_t));
                    }
                }
            #endif
        }
            
    } while (0);
    return ret_status;
}
#else
static COMM_RET db_user_time_passage_group_t(const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf, int filefd)
{
    COMM_RET ret_status = ERROR_OK;
    // bool modify = false;
    // uint8_t cnt = 0;
    db_user_time_t user_time;
    db_user_t user_data_tmp;
    int tpgid_exist_flag = 0;
    // uint32_t userdata_offset[8];
    do
    {
        #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            {
                if (NULL == cachebuf || 0 > filefd || NULL == user_time_data || (size < 1))
                {
                    UM_DEBUG("%s-----Param error.size is %d  L----%d\r\n", __func__,size,__LINE__);
                    break;
                }
            }
        #else
            if (NULL == user_time_data || 0 > filefd)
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
            memcpy(&user_time, &user_time_data[loop], sizeof(db_user_time_t));
            #if (Time_Group_DEBUG)
                UM_DEBUG("%s-----> user_time.TpgID is %u.L-----%d\n", __func__,user_time.TpgID,__LINE__);
            #endif
            if ((user_time.TpgID >= 0xff) ||  (user_time.TpgID == CARD_BE_DELETE) )
            {
                UM_DEBUG("%s-----TpgID valid, L----%d\r\n", __func__,__LINE__);                 
                continue;
            }
            #if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
                uint32_t offset = 0;
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    offset = cachebuf[i].m_pair.m_offset;
                    if (cachebuf[i].m_pair.m_key != 0) //用户id存在
                    {                        
                        // db_find_user(user.user_id, &user_data_tmp, cachebuf);
                        int ret = db_find_user_byuserid(cachebuf[i].m_pair.m_key, &user_data_tmp, cachebuf, filefd);
                        // printf("db_user_time_passage_group_t------> ret:%d.L-----%d\n", ret, __LINE__);
                        if(ret == 0)
                        {
                            for(int i = 0; i < USER_TIMES_MAX; i++)
                            {
                                if((user_data_tmp.TpgID[i] == user_time.TpgID) && (user_time.TpgID != 0))
                                {
                                    #if (Time_Group_DEBUG)
                                    UM_DEBUG("1 user_data_tmp.TpgID[%d]:%u\n", i, user_data_tmp.TpgID[i]);
                                    UM_DEBUG("1 user_data_tmp.user_id:%u\n", user_data_tmp.user_id);
                                    UM_DEBUG("时间策略ID已存在,则清除该策略ID\n");
                                    #endif
                                    user_data_tmp.TpgID[i] = 0;
                                    tpgid_exist_flag = 1;
                                    break;
                                }
                            }
                        }
                        
                        if(tpgid_exist_flag)
                        {
                            tpgid_exist_flag = 0;
                            um_fs_seek(filefd, offset, SEEK_SET);
                            int user_size = um_fs_write(filefd, &user_data_tmp, sizeof(db_user_t));
                            if (user_size < 1)
                            {
                                UM_DEBUG("%s-----fwrite users.db failed .  L----%d\r\n", __func__,__LINE__);
                                ret_status = ERROR_DB;
                            }
                        }                        
                        memset(&user_data_tmp, 0, sizeof(db_user_t));
                    }
                }
            #endif
        }
            
    } while (0);
    return ret_status;
}
#endif
/**************************************************************************************
* FunctionName   : db_add_user_time_passage_group() // 删除用户时，同步删除用户时间策略关联
* Description    : 删除用户关联时间策略表，并返回结果
* EntryParameter :  user_time_data:时间策略表ID, 
                   size:策略ID个数, cachebuf:用户索引表
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
COMM_RET db_del_user_time_passage_group_t(const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf)
{
    COMM_RET ret = ERROR_DB;
    #if (DEBUG)
    int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_usersfile > 0)
    {
        UM_DEBUG("s_usersfile is not null! L---%u\r\n",__LINE__);
        s_usersfile_close();
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_usersfile < 0)
    {
        #if (DEBUG)
        errNum = errno;
        UM_DEBUG("%s----- errNum:%d, reason:%s L---%u\r\n", __func__,errNum,strerror(errNum),__LINE__);
        #else
        UM_DEBUG("%s---- open file users.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_usersfile, sizeof(db_table_t), SEEK_SET);
#endif
    ret = db_user_time_passage_group_t(user_time_data, size, cachebuf, s_usersfile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_usersfile_close();
    file_unclock();
    return ret;
}

void users_init(void)
{
    if (um_fs_exist(DEFAULT_USERDB_WR_FILENAME) == 1) //文件存在
    {
        UM_DEBUG("filename:%s,existed\r\n", DEFAULT_USERDB_WR_FILENAME);
        int file_size = um_fs_filesize(DEFAULT_USERDB_WR_FILENAME);
        if(file_size < 0)
        {
            UM_DEBUG("get user file size fail");
            s_usersfile_close();
            return;
        }
        #if (ENABLE_CHECK_TABLE_HEADER)
        g_status->phone_count = (file_size-sizeof(db_table_t))/sizeof(db_user_t);
        #else
        g_status->phone_count = file_size/sizeof(db_user_t);
        #endif
        UM_DEBUG("success get filename:%s,file_size:%d,g_status->phone_count:%d\n", DEFAULT_USERDB_WR_FILENAME, file_size, g_status->phone_count);
        return ;
    }
    s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
    if (s_usersfile < 0)
    {
        UM_DEBUG("%s,um_fs_open faile! L---[%d]\r\n", __func__,__LINE__);
        s_usersfile_close();
        return ;
    }
    int file_size = um_fs_filesize(DEFAULT_USERDB_WR_FILENAME);
    if(file_size < 0)
    {
        UM_DEBUG("get user file size fail");
        s_usersfile_close();
        return;
    }
    #if (ENABLE_CHECK_TABLE_HEADER)
    g_status->phone_count = (file_size-sizeof(db_table_t))/sizeof(db_user_t);
    #else
    g_status->phone_count = file_size/sizeof(db_user_t);
    #endif
    UM_DEBUG("success get filename:%s,file_size:%d,g_status->phone_count:%d\n", DEFAULT_USERDB_WR_FILENAME, file_size, g_status->phone_count);
    // int close_result = um_fs_close(s_usersfile);
    // if(close_result < 0)
    //     UM_DEBUG("users flie close fail!s_usersfile:%d\n", s_usersfile);
#if 0
    db_user_t user1;
    do{
        // s_usersfile = um_fs_open(DEFAULT_USERDB_WR_FILENAME, UM_FS_RB);
        // if (s_usersfile < 0)
        // {
        //     UM_DEBUG("um_fs_open faile! L---[%d]\r\n", __LINE__);
        //     um_fs_close(s_usersfile);
        //     return ;
        // }
#if (!ENABLE_FILES_NOCACHE)
    #if (USERS_CACHE_INDEX)
        if(users)
            free(users);
        users = (cache_buf_t *)malloc(USERS_MAX * sizeof(cache_buf_t));
        if (users == NULL)
        {
            UM_DEBUG("users malloc error! L---[%d]\r\n", __LINE__);
            s_usersfile_close();
            return ;
        }
        memset(users, 0, USERS_MAX * sizeof(cache_buf_t));
    #else
        if(users_buf)
            free(users_buf);
        users_buf = (db_user_t *)malloc(USERS_MAX * sizeof(db_user_t));
        if (users_buf == NULL)
        {
            UM_DEBUG("users_buf malloc error! L---[%d]\r\n", __LINE__);
            s_usersfile_close();
            return ;
        }
        memset(users_buf, 0, USERS_MAX * sizeof(db_user_t));
    #endif
#endif       
        
        for (int i = 0; i < db_dev_info_get()->max_count; i++)
        {
            int result = um_fs_read(s_usersfile, &user1, sizeof(db_user_t));
            if((result == 0) && (((i+1)*sizeof(db_user_t)) >= (uint32_t)file_size))
            {
                UM_DEBUG("read users file end.\n");
                UM_DEBUG(" read users fail filename:%s\n", DEFAULT_USERDB_WR_FILENAME);
                break;
            }
            if ((user1.user_id != PHONE_BE_DELETE) && (user1.user_id != PHONE_BE_VAILD))
            {
        #if (!ENABLE_FILES_NOCACHE)
            #if (USERS_CACHE_INDEX)
                users[i].m_pair.m_key = user1.user_id;
                users[i].m_pair.password_key = user1.password;
                users[i].m_pair.m_offset = (um_fs_seek(s_usersfile, 0, UM_FS_SEEK_CUR) - sizeof(cache_buf_t));//(ftell(s_user_fd) - sizeof(db_user_t));
            #else
                memcpy(&users_buf[i], &user1, sizeof(db_user_t));
            #endif  
        #endif
                g_status->phone_count++;
                /*
                // UM_DEBUG("user1.user_id:%u,user1.m_start_time:%u,user1.m_stop_time:%u,user1.access:%u,user1.group:%d,user1.disable:%d,user1.name:%s\r\n",user1.user_id\
                // ,user1.m_start_time,user1.m_stop_time,user1.access,user1.group,user1.disable,user1.name);
                */
            }
        }
        UM_DEBUG("%s-----> g_status->phone_count:%d\r\n",__func__, g_status->phone_count);
    }while(0);
#endif
    s_usersfile_close();
    UM_DEBUG("init users file end\n");
    return ;
}




#endif