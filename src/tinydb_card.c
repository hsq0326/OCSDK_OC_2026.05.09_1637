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

#if (CARD_DB_ENABLE)
    #if (ENABLE_SPIFFS_TABLE)
        #define DEFAULT_CARDDB_WR_FILENAME "/spiffs/cards.db"
    #elif (ENABLE_LITTLEFS_TABLE)
        #define DEFAULT_CARDDB_WR_FILENAME "/littlefs/cards.db"
    #endif
// #define DEFAULT_CARDDB_CPY_FILENAME "/spiffs/cardscpy.db"
static int s_cardsfile = -1;
// extern uint32_t g_card_count;

static void s_cardfile_close(void)
{
    um_fs_close(s_cardsfile);
    s_cardsfile =  -1; 
    return;
}
#if (CARDS_CACHE_INDEX) 
cache_card_t *cards;
#else
db_card_t *cards_buf;
#endif

/**************************************************************************************
* FunctionName   : db_find_card_bycards()
* Description    : 循环遍历查找cardss中相应的card_no，并返回card数据
* EntryParameter : id:card_no, card:返回查找到的card_data, cachebuf:卡索引表， filefd：文件流指针
* ReturnValue    : 0:查找成功、非0:查找失败
**************************************************************************************/
#if (CARDS_CACHE_INDEX)
int32_t db_find_card_bycards(uint32_t id, db_card_t *card, cache_card_t *cachebuf, int filefd)
#else
int32_t db_find_card_bycards(uint32_t id, db_card_t *card, /*cache_card_t*/db_card_t *cachebuf, int filefd)
#endif
{
    int ret_status = -1;
    do
    {
    #if (ENABLE_FILES_NOCACHE)
        unused(cachebuf);
        if (filefd < 0 || NULL == card)
    #else
        if (NULL == cachebuf || filefd < 0 || NULL == card)
    #endif
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s---- Param error! L---%d\r\n",__func__,__LINE__);
            #endif
            break;
        }
        if (id < 1)
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s---- id number input error! L---%d\r\n",__func__,__LINE__);
            #endif
            ret_status = -1;
            break;
        }
        
        #if (!ENABLE_FILES_NOCACHE)
        uint32_t offset = 0;
        #endif
        for (int i = 0; i < db_dev_info_get()->max_count; i++)
        {
        #if (ENABLE_FILES_NOCACHE)
            int result = um_fs_read(filefd, card, sizeof(db_card_t));
            if (result > 1)
            {
                #if (DEBUG)
                    UM_DEBUG("%s: i:%d, result: %d, card->card_no is %u\r\n", __func__, i, result, card->card_no);
                #endif
                if(card->card_no == id)
                {
                    #if (DEBUG)
                        UM_DEBUG("%s-------->i:[%d].card->card_no is %u \r\n", __func__,i, card->card_no);
                    #endif
                    ret_status = 0;
                    break;
                }
            }
            else
            {
                #if (TINYDB_CARD_DEBUG)
                    UM_DEBUG("%s: i:%d, result: %d\r\n", __func__, i, result);
                #endif
                break;
            }
        #else
            if (cachebuf[i].m_key == id)
            {
                offset = cachebuf[i].m_offset;
                #if (DEBUG)
                    UM_DEBUG("i is %d, id is %u \r\n", i, id);
                    UM_DEBUG("offset is %d\n", offset);
                #endif
                ret_status = 0;
                break;
            }
        #endif
        }
        if (ret_status < 0) //未找到卡片
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s, ret_status:%d L---%d\r\n", __func__, ret_status, __LINE__);
            #endif
            return ret_status;
        }
    #if (!ENABLE_FILES_NOCACHE)
        UM_DEBUG("%s: offset: %d\r\n", __func__, offset);
        um_fs_seek(filefd, offset, SEEK_SET);
        int result = um_fs_read(filefd, card, sizeof(db_card_t));
        if (result > 0)
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s: result: %d\r\n", __func__, result);
            #endif
            ret_status = 0;
        }
    #endif
    #if (TINYDB_CARD_DEBUG)
        // UM_DEBUG("card->user_id = %u\r\n",card->user_id);
    #endif
    } while (0);

    return ret_status;
}

/**************************************************************************************
* FunctionName   : db_find_card()
* Description    : 查找cards中与参数id相对应的card_data，并返回结果
* EntryParameter : id:card_no, card: card_data, cachebuf:卡表索引cards
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (CARDS_CACHE_INDEX)
bool db_find_card(uint32_t id, db_card_t *card, cache_card_t *cachebuf)
#else
bool db_find_card(uint32_t id, db_card_t *card, /*cache_card_t*/db_card_t *cachebuf)
#endif
{
    int32_t ret = -1;
    // db_table_t card_table;
    #if (FILE_WR_TIME)
        double runTime_w = 0;
        struct timeval timeStart_w, timeEnd_w;
        gettimeofday(&timeStart_w, NULL);
        UM_DEBUG("open file cards.db start! L---[%d]\r\n", __LINE__);
    #endif
    #if (TINYDB_CARD_DEBUG)
    // int errNum = 0;
    #endif
    if (!file_clock()) {
        return false;
    }
    if(s_cardsfile > 0)
    {
        UM_DEBUG("s_cardsfile is not null! L---%u\r\n",__LINE__);
        s_cardfile_close();
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_RB);
    if (s_cardsfile < 0)
    {    
        #if (TINYDB_CARD_DEBUG)
        // errNum = errno;
        // UM_DEBUG("errNum:%d, reason:%s L---%u\r\n",errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file cards.db error!  [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return false;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_cardsfile, sizeof(db_table_t), SEEK_SET);
#endif   
    ret = db_find_card_bycards(id, card, cachebuf, s_cardsfile);
#if (TINYDB_CARD_DEBUG)
    if(ret == 0)
        UM_DEBUG("%s -> ret: %d ,card.card_no:%u,card.user_id:%u  \r\n", __func__, ret, card->card_no, card->user_id);
#endif
    s_cardfile_close();
    file_unclock();
    #if (FILE_WR_TIME)
        UM_DEBUG("open file cards.db end! L---[%d]\r\n", __LINE__);
        //计算运行时间
        gettimeofday(&timeEnd_w, NULL);
        runTime_w = (timeEnd_w.tv_sec - timeStart_w.tv_sec) + (double)(timeEnd_w.tv_usec - timeStart_w.tv_usec) / 1000000;
        UM_DEBUG("runTime_w is %lf s\n\n", runTime_w);
    #endif
#if (TINYDB_CARD_DEBUG)
    UM_DEBUG("close file cards.db the end!ret:%d, L---[%d]\r\n",ret, __LINE__);
#endif
    if (ret < 0)
        return false;
    else
        return true;
}
/**************************************************************************************
* FunctionName   : db_find_card_byuserid_cb()
* Description    : 循环遍历查找cards中相应的card_no，并返回card数据
* EntryParameter : id:userid, card:返回查找到的card_data, cachebuf:卡索引表， filefd：文件流指针
* ReturnValue    : 0:查找成功、非0:查找失败
**************************************************************************************/
#if (CARDS_CACHE_INDEX)
int32_t db_find_card_byuserid_cb(uint32_t id, db_card_t *card, cache_card_t *cachebuf, int filefd)
#else
int32_t db_find_card_byuserid_cb(uint32_t id, db_card_t *card, db_card_t *cachebuf, int filefd)
#endif
{
    int ret_status = -1;
    do
    {
    #if (ENABLE_FILES_NOCACHE)
        unused(cachebuf);
        if (0 > filefd || NULL == card)
    #else
        if (NULL == cachebuf || 0 > filefd || NULL == card)
    #endif
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s---- Param error! L---%d\r\n",__func__,__LINE__);
            #endif
            break;
        }
        if (id < 1)
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s---- id number input error! L---%d\r\n",__func__,__LINE__);
            #endif
            ret_status = -1;
            break;
        }
        #if (CARDS_CACHE_INDEX)
        uint32_t offset = 0;
        #endif
        // UM_DEBUG("g_card_count : %u .\r\n",g_card_count);
        
        for (int i = 0; i < db_dev_info_get()->max_count; i++)
        {
        #if (ENABLE_FILES_NOCACHE)
            int readSize = um_fs_read(filefd, card, sizeof(db_card_t));
            if (readSize > 1)
            {
            #if (DEBUG)
                UM_DEBUG("%s: readSize: %d\r\n", __func__, readSize);
            #endif
                if((card->user_id == id) || (card->card_no == id))
                {
                    #if (FILE_DEBUG)
                        UM_DEBUG("%s-------->i:[%d].user_buf.user_id is %u \r\n", __func__,i, user->user_id);
                    #endif
                    ret_status = 0;
                    break;
                }
            }
            else
            {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s: i:%d, readSize: %d\r\n", __func__, i, readSize);
            #endif
                break;
            }
            #else
            if (cachebuf[i].m_key == id)
            {
                offset = cachebuf[i].m_offset;
                #if (DEBUG)
                    UM_DEBUG("i is %d, id is %u \r\n", i, id);
                    UM_DEBUG("offset is %d\n", offset);
                #endif
                ret_status = 0;
                break;
            }
        #endif
        }
        if (ret_status < 0) //未找到卡片
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s, ret_status:%d \r\n", __func__, ret_status);
            #endif
            return ret_status;
        }
    #if (!ENABLE_FILES_NOCACHE)
        UM_DEBUG("%s: offset: %d\r\n", __func__, offset);
        um_fs_seek(filefd, offset, SEEK_SET);
        int result = um_fs_read(filefd, card, sizeof(db_card_t));
        if (result > 0)
        {
            #if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s: result: %d\r\n", __func__, result);
            #endif
            ret_status = 0;
        }
    #endif
        #if (TINYDB_CARD_DEBUG)
        // UM_DEBUG("card->user_id = %u, card->card_no = %u\r\n",card->user_id, card->card_no);
        #endif
    } while (0);

    return ret_status;
}

/**************************************************************************************
* FunctionName   : db_find_card_byuserid()
* Description    : 查找cards中与参数id相对应的card_data，并返回结果
* EntryParameter : id:userid, card: card_data, cachebuf:卡表索引cards
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (CARDS_CACHE_INDEX)
bool db_find_card_byuserid(uint32_t id, db_card_t *card, cache_card_t *cachebuf)
#else
bool db_find_card_byuserid(uint32_t id, db_card_t *card, db_card_t *cachebuf)
#endif
{
    int32_t ret = -1;
    #if (FILE_WR_TIME)
        double runTime_w = 0;
        struct timeval timeStart_w, timeEnd_w;
        gettimeofday(&timeStart_w, NULL);
        UM_DEBUG("open file cards.db start! L---[%d]\r\n", __LINE__);
    #endif
    if (!file_clock()) {
        return false;
    }
    if(s_cardsfile > 0)
    {
        UM_DEBUG("s_cardsfile is not null! L---%u\r\n",__LINE__);
        s_cardfile_close();
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_RB);
    if (s_cardsfile < 0)
    {
        #if (TINYDB_CARD_DEBUG)
        UM_DEBUG("%s---- open file cards.db error! [L]---%d\r\n",__func__,__LINE__);
        #endif
        file_unclock();
        return false;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_cardsfile, sizeof(db_table_t), SEEK_SET);
#endif   
    ret = db_find_card_byuserid_cb(id, card, cachebuf, s_cardsfile);
    #if (TINYDB_CARD_DEBUG)
        if(ret == 0)
            UM_DEBUG("%s -> ret: %d ,card.card_no:%u,card.user_id:%u  \r\n", __func__, ret, card->card_no, card->user_id);
    #endif
    s_cardfile_close();
    file_unclock();
    #if (FILE_WR_TIME)
        UM_DEBUG("open file cards.db end! L---[%d]\r\n", __LINE__);
        //计算运行时间
        gettimeofday(&timeEnd_w, NULL);
        runTime_w = (timeEnd_w.tv_sec - timeStart_w.tv_sec) + (double)(timeEnd_w.tv_usec - timeStart_w.tv_usec) / 1000000;
        UM_DEBUG("runTime_w is %lf s\n\n", runTime_w);
    #endif
    #if (TINYDB_CARD_DEBUG)
    UM_DEBUG("close file cards.db the end!ret:%d, L---[%d]\r\n",ret, __LINE__);
    #endif
    if (ret < 0)
        return false;
    else
        return true;
}
#if (ENABLE_FILES_NOCACHE)
static COMM_RET db_card_serial_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf, int filefd)
{
    unused(id);
    unused(cachebuf);
    COMM_RET ret_status = ERROR_DB;
    bool modify = false;
    db_card_t card;
    db_card_t card_tmp;
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (0 > filefd || NULL == card_data || (size < 1))
            {
#if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s-----Param error, L----%d\r\n", __func__,__LINE__);
#endif
                break;
            }
        }
#else
            if (NULL == card_data || 0 > filefd)
            {
#if (TINYDB_CARD_DEBUG)                
                UM_DEBUG("%s-----Param error, L----%d\r\n", __func__,__LINE__);
#endif
                break;
            }
            if (id < 1)
            {
#if (TINYDB_CARD_DEBUG) 
                UM_DEBUG("%s-----id number input error, L----%d\r\n", __func__,__LINE__);
#endif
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
                if (g_status->card_count >= db_dev_info_get()->card_max_count)
                #else
                if (db_dev_info_get()->card_count >= db_dev_info_get()->card_max_count)
                #endif
                {
                    #if(TINYDB_CARD_DEBUG)
                        printf("card_count > card_count. %u\r\n", g_status->card_count);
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
                if (0 >= g_status->card_count)
                #else
                if (0 >= db_dev_info_get()->card_count)
                #endif
                {
#if (TINYDB_CARD_DEBUG)
                    UM_DEBUG("0 >= card_count. %d\r\n", g_status->card_count);
#endif
                    ret_status = ERROR_EMPTY_COUNT;
                    break;
                }
            }

            if (netorder) //获取卡号
            {
                // memcpy_with_netorder((uint8_t *)&card, &card_data[loop], sizeof(db_card_t));
                card.user_id = card_data[loop].user_id;
                card.card_no = card_data[loop].card_no;
            }
            else
            {
                // memcpy((uint8_t *)&card, &card_data[loop], sizeof(db_card_t));
                card.user_id = card_data[loop].user_id;
                card.card_no = card_data[loop].card_no;
            }
#if (DEBUG)
            UM_DEBUG(" card.card_no is %u\n", card.card_no);
#endif
            if (add)
            {
                if ((card.card_no >= CARD_BE_VAILD) || (card.user_id >= CARD_BE_VAILD) || (card.card_no == CARD_BE_DELETE) || (card.user_id == CARD_BE_DELETE))
                {
                    UM_DEBUG("%s-----card_no or user_id valid, L----%d\r\n", __func__,__LINE__);
                    continue;
                }
            }
            else
            {
                if ((card.card_no >= CARD_BE_VAILD) || (card.card_no == CARD_BE_DELETE))
                {
                    UM_DEBUG("%s-----card_no or user_id valid, L----%d\r\n", __func__,__LINE__);
                    continue;
                }
            }
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
            uint32_t offset = 0;
            uint32_t offset_tmp = 0;
            db_card_t card_cachedata;
            for (int i = 0; i < db_dev_info_get()->max_count; i++)
            {
                int readSize = um_fs_read(filefd, &card_cachedata, sizeof(db_card_t));
                if(readSize < 1)
                {
                    UM_DEBUG("%s-----fread card.db end.i is %d.L-----%d\r\n",__func__,i,__LINE__);
                    offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_card_t));//(ftell(filefd) - sizeof(db_card_t));
                    break;
                }
                offset = (um_fs_seek(filefd, 0, UM_FS_SEEK_CUR) - sizeof(db_card_t));//(ftell(filefd) - sizeof(db_card_t));
                if(add)
                {
                    if ((card_cachedata.card_no == CARD_BE_DELETE) || (card_cachedata.card_no == CARD_BE_VAILD))
                    {
                        offset_tmp = offset;
                        #if (DEBUG)
                        UM_DEBUG("%s------i is %d.card_cachedata.card_no is null,offset_tmp:%u L------%d\r\n",__func__,i,offset_tmp,__LINE__);
                        #endif
                    } 
                }
                
            #if (FILE_DEBUG)
                UM_DEBUG("%s---- offset is %d,L----->%d\n", __func__, offset, __LINE__);
                UM_DEBUG("%s----card_cachedata.card_no:%u, card.card_no:%u,L----->%d\r\n", __func__, card_cachedata.card_no, card.card_no, __LINE__);
            #endif
                if ((card_cachedata.card_no == card.card_no) && (card.card_no != 0)) //已存在
                {
                    if (!add)
                    {
#if (DEBUG)
                        UM_DEBUG(" db_card_serial_MQTT  i is %d\n", i);
                        UM_DEBUG(" db_card_serial_MQTT  offset is %d\n", offset);
#endif
                        um_fs_seek(filefd, offset, SEEK_SET);
                        memset(&card_tmp, 0x0, sizeof(db_card_t));
                        int card_size = um_fs_write(filefd, &card_tmp, sizeof(db_card_t));
                        if (card_size < 1)
                        {
                            UM_DEBUG("%s-----fwrite card.db  failed.card_size is %d  L----%d\r\n", __func__,card_size,__LINE__);
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            // db_dev_info_get()->card_count--;
                            g_status->card_count--; 
                            ret_status = ERROR_OK;
                        }
                        modify = true;
                    }
                    else
                    {
                        card_cachedata.card_no = card.card_no;
                        um_fs_seek(filefd, offset, SEEK_SET);
                        int card_size = um_fs_write(filefd, &card, sizeof(db_card_t));
                        if (card_size < 1)
                        {
                            UM_DEBUG("%s-----fwrite card.db  failed.card_size is %d  L----%d\r\n", __func__,card_size,__LINE__);
                            ret_status = ERROR_DB;
                        }
                        else
                        {
                            ret_status = ERROR_OK;
                            modify = true;
                        }
                    }
                    break;
                }
                else
                    modify = false;
            }

            if (add && (!modify))
            {
            #if (DEBUG)
                UM_DEBUG("添加卡号，并且该卡号不存在卡表中.\r\n");
            #endif
                if (add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if (g_status->card_count >= db_dev_info_get()->max_count)
                    #else
                    if (db_dev_info_get()->card_count >= db_dev_info_get()->max_count)
                    #endif
                    {
                        #if(TINYDB_CARD_DEBUG)
                            UM_DEBUG("card_count > card_count. %u\r\n", g_status->card_count);
                        #endif
                        ret_status = ERROR_MAX_COUNT;
                        break;
                    }
                }
                if(offset_tmp >= sizeof(db_table_t))
                    offset = offset_tmp;
                else
                    offset += sizeof(db_card_t);
                #if (FILE_DEBUG)
                    UM_DEBUG("add a new card. offset is %d.L----->%d\n", offset, __LINE__);
                #endif
                um_fs_seek(filefd, offset, SEEK_SET);
                
                int card_size = um_fs_write(filefd, &card, sizeof(db_card_t));
                if (card_size < 1)
                {
                    UM_DEBUG("%s-----fwrite card.db  failed.card_size is %d  L----%d\r\n", __func__,card_size,__LINE__);
                    ret_status = ERROR_DB;
                }
                else
                {
                    g_status->card_count++;
                    // db_dev_info_get()->card_count++;
                    ret_status = ERROR_OK;
                }
            }
            else if (add && (modify))
            {
                ret_status = ERROR_OK;
            }
            #if (DEBUG)
                UM_DEBUG(" offset  is %u\n", offset);
            #endif
            memset(&card, 0x0, sizeof(db_card_t));
        }
#endif
    } while (0);
    return ret_status;
}
#else
#if (CARDS_CACHE_INDEX)
static COMM_RET db_card_serial_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf, int filefd)
#else
static COMM_RET db_card_serial_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, /*cache_card_t*/db_card_t *cachebuf, int filefd)
#endif
{
    COMM_RET ret_status = ERROR_DB;
    bool modify = false;
    db_card_t card;
    unused(id);
    do
    {
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
        {
            if (NULL == cachebuf || filefd < 0 || NULL == card_data || (size < 1))
            {
#if (TINYDB_CARD_DEBUG)
                UM_DEBUG("%s-----Param error, L----%d\r\n", __func__,__LINE__);
#endif
                UM_DEBUG("%s-----filefd:%d, size:%d, L----%d\r\n", __func__,filefd,size,__LINE__);
                break;
            }
        }
#else
            if (NULL == card_data || filefd < 0)
            {
#if (TINYDB_CARD_DEBUG)                
                UM_DEBUG("%s-----Param error, L----%d\r\n", __func__,__LINE__);
#endif
                break;
            }
            if (id < 1)
            {
#if (TINYDB_CARD_DEBUG) 
                UM_DEBUG("%s-----id number input error, L----%d\r\n", __func__,__LINE__);
#endif
                ret_status = ERROR_DB;
                break;
            }
#endif
            for (uint8_t loop = 0; loop < (size); loop++)
            {
                if(!add)
                {
                    #if (ENABLE_CACHE_COUNT)
                    if (0 >= g_status->card_count)
                    #else
                    if (0 >= db_dev_info_get()->card_count)
                    #endif
                    {
#if (TINYDB_CARD_DEBUG)
                        UM_DEBUG("0 >= card_count. %d\r\n", g_status->card_count);
#endif
                        ret_status = ERROR_EMPTY_COUNT;
                        break;
                    }
                }
                if (netorder) //获取卡号
                {
                    card.user_id = card_data[loop].user_id;
                    card.card_no = card_data[loop].card_no;
                }
                else
                {
                    card.user_id = card_data[loop].user_id;
                    card.card_no = card_data[loop].card_no;
                }
#if (DEBUG)
                UM_DEBUG(" card.card_no is %u\n", card.card_no);
#endif
                if (add)
                {
                    if ((card.card_no >= CARD_BE_VAILD) || (card.user_id >= CARD_BE_VAILD) || (card.card_no == CARD_BE_DELETE) || (card.user_id == CARD_BE_DELETE))
                    {
#if (TINYDB_CARD_DEBUG)
                        UM_DEBUG("%s-----card_no or user_id valid, L----%d\r\n", __func__,__LINE__);
#endif
                        continue;
                    }
                }
                else
                {
                    if ((card.card_no >= CARD_BE_VAILD) || (card.card_no == CARD_BE_DELETE))
                    {
#if (TINYDB_CARD_DEBUG)
                        UM_DEBUG("%s-----card_no or user_id valid, L----%d\r\n", __func__,__LINE__);
#endif                  
                        continue;
                    }
                }
#if (defined TINYDB_USE_CACHE_INDEX && TINYDB_USE_CACHE_INDEX > 0)
                uint32_t offset = 0;
                for (int i = 0; i < db_dev_info_get()->max_count; i++)
                {
                    #if (CARDS_CACHE_INDEX)
                    if ((cachebuf[i].m_key == card.card_no) && (card.card_no != 0)) //已存在
                    #else
                    if ((/*cachebuf[i].m_key*/cachebuf[i].card_no == card.card_no) && (card.card_no != 0)) //已存在
                    #endif
                    {
                        #if (TINYDB_CARD_DEBUG)
                            UM_DEBUG("Card number already exists. i is %d\r\n", i);
                        #endif
                        #if (CARDS_CACHE_INDEX)
                        offset = cachebuf[i].m_offset;
                        #else
                            #if (ENABLE_CHECK_TABLE_HEADER)
                            offset = (i) * sizeof(db_card_t) + sizeof(db_table_t); 
                            #else
                            offset = (i) * sizeof(db_card_t); 
                            #endif
                        #endif
                        if (!add)
                        {
                            #if (TINYDB_CARD_DEBUG)
                                UM_DEBUG(" db_card_serial  i is %d\n", i);
                                UM_DEBUG(" db_card_serial  offset is %d\n", offset);
                                // cachebuf[i].m_pair.m_key = 0;
                                // cachebuf[i].m_pair.m_offset = 0;
                                // cachebuf[i].m_count = 0;
                            #endif
                            memset(&cachebuf[i], 0, sizeof(cache_card_t));
                            // db_dev_info_get()->card_count--;
                            // g_card_count--;
                            g_status->card_count--;
                            modify = true;
                        }
                        else
                        {
                        #if (CARDS_CACHE_INDEX)
                            cachebuf[i].m_key = card.card_no;
                        #else
                            cachebuf[i].card_no = card.card_no;
                            cachebuf[i].user_id = card.user_id;
                        #endif
                            modify = true;
                            #if (DEBUG)
                                UM_DEBUG("tinydb_user: card already exists! user.card_no is %u\r\n", card.card_no);
                            #endif
                        }
                        ret_status = ERROR_OK;
                        break;
                    }
                    else
                        modify = false;
                }

                if (add && (!modify))
                {
                #if (TINYDB_CARD_DEBUG)
                    UM_DEBUG("Add card number, and the card number does not exist in the card table.\r\n");
                #endif
                    if (add)  //添加卡时，优先查找卡表中是否已存在，不存在且表已满，回复表已满
                    {
                        #if (ENABLE_CACHE_COUNT)
                        if (g_status->card_count >= db_dev_info_get()->max_count)
                        #else
                        if (db_dev_info_get()->card_count >= db_dev_info_get()->max_count)
                        #endif
                        {
                            #if(TINYDB_CARD_DEBUG)
                                UM_DEBUG("card_count > card_count. %u\r\n", g_status->card_count);
                            #endif
                            ret_status = ERROR_MAX_COUNT;
                            break;
                        }
                    }
                    for (int i = 0; i < db_dev_info_get()->max_count; i++)
                    {
                    #if (CARDS_CACHE_INDEX)
                        if ((cachebuf[i].m_key == CARD_BE_DELETE) || (cachebuf[i].m_key == CARD_BE_VAILD))
                    #else
                        if ((/*cachebuf[i].m_key*/cachebuf[i].card_no == CARD_BE_DELETE) || (/*cachebuf[i].m_key*/cachebuf[i].card_no == CARD_BE_VAILD))
                    #endif
                        {
                            #if (ENABLE_CHECK_TABLE_HEADER)
                            offset = (i) * sizeof(db_card_t) + sizeof(db_table_t); 
                            #else
                            offset = (i) * sizeof(db_card_t); //cachebuf[i].m_pair.m_offset;
                            #endif
                            #if (CARDS_CACHE_INDEX)
                            cachebuf[i].m_key = card.card_no;
                            cachebuf[i].m_offset = offset;
                            #else
                            cachebuf[i].card_no = card.card_no;
                            cachebuf[i].user_id = card.user_id;
                            #endif
                            // cachebuf[i].m_count = i;
                            #if (DEBUG)
                                UM_DEBUG(" db_card_serial i  is %d\n", i);
                                UM_DEBUG(" db_card_serial offset is %d\n", offset);
                            #endif
                            // g_card_count++;
                            // db_dev_info_get()->card_count++;
                            g_status->card_count++;
                            ret_status = ERROR_OK;
                            break;
                        }
                    }
                }
                else if (add && (modify))
                {
                    ret_status = ERROR_OK;
                }
                #if (DEBUG)
                    UM_DEBUG(" offset  is %u\n", offset);
                #endif
            // 跳转到指定偏移位置写数据
            // if(offset > 1)
                if (ret_status == ERROR_OK)
                {
                    #if (TINYDB_CARD_DEBUG)
                        UM_DEBUG("%s,ret_status:%d   offset:%u, L----%d\r\n", __func__, ret_status, offset, __LINE__);
                    #endif
                    um_fs_seek(filefd, offset, SEEK_SET);
                    // for(uint8_t loop=0;loop<(size/4);loop++)
                    {
                        if (!add)
                        {
                            memset(&card, 0, sizeof(db_card_t));
                        }
                        int card_size = um_fs_write(filefd, &card, sizeof(db_card_t));
                        if (card_size < 1)
                        {
                            UM_DEBUG("%s-----um_fs_write card.db failed,card_size is %d L----%d\r\n", __func__,card_size,__LINE__);
                            ret_status = ERROR_DB;
                        }
                    }
                }
                else
                    ret_status = ERROR_DB;
                memset(&card, 0, sizeof(db_card_t));
#endif 
        } 
    }while(0);

    return ret_status;
}
#endif
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t*cachebuf)
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t*cachebuf)
#else
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, /*cache_card_t*/db_card_t *cachebuf)
#endif
#endif
{
    unused(add);
    COMM_RET ret = ERROR_DB;
    #if (TINYDB_CARD_DEBUG)
    // int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_cardsfile > 0)
    {
        UM_DEBUG("s_cardsfile:%d is not null! L---%u\r\n",s_cardsfile,__LINE__);
        s_cardfile_close();
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_cardsfile < 0)
    {      
        #if (TINYDB_CARD_DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- open file cards.db error! errNum:%d, reason:%s [L]---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file cards.db error! s_cardsfile:%d [L]---%d\r\n",__func__,s_cardsfile,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_cardsfile, sizeof(db_table_t), SEEK_SET);
#endif 
    ret = db_card_serial_MQTT(add, netorder, id, card_data, size, cachebuf, s_cardsfile);
#if 1//(DEBUG)
    UM_DEBUG("%s: ret is %d, g_status->card_count:%d\r\n", __func__, ret, g_status->card_count);
#endif
    s_cardfile_close();
    file_unclock();
    return ret;
}
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf)
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf)
#else
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, /*cache_card_t*/db_card_t *cachebuf)
#endif
#endif
{
    unused(add);
    COMM_RET ret = ERROR_DB;
    ret = db_add_card_MQTT(add, netorder, id, card_data, size, cachebuf);
 #if 0   
    #if (TINYDB_CARD_DEBUG)
    // int errNum = 0;
    #endif
    if (!file_clock()) {
        return ret;
    }
    if(s_cardsfile > 0)
    {
        UM_DEBUG("s_cardsfile is not null! L---%u\r\n",__LINE__);
        s_cardfile_close();
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
    if (s_cardsfile < 0)
    {
        #if (TINYDB_CARD_DEBUG)
        // errNum = errno;
        // UM_DEBUG("%s---- open file cards.db error! errNum:%d, reason:%s [L]---%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file cards.db error! s_cardsfile:%d [L]---%d\r\n",__func__,s_cardsfile,__LINE__);
        #endif
        file_unclock();
        return ret;
    }
#if (ENABLE_CHECK_TABLE_HEADER)
    um_fs_seek(s_cardsfile, sizeof(db_table_t), SEEK_SET);
#endif    
    ret = db_card_serial_MQTT(add, netorder, id, card_data, size, cachebuf, s_cardsfile);
#if (DEBUG)
    UM_DEBUG("%s: ret is %d\r\n", __func__, ret);
#endif
    s_cardfile_close();
    file_unclock();
#endif
    return ret;
}

/**************************************************************************************
* FunctionName   : db_del_Allcard_data()
* Description    : 删除cards中的card_data，并返回结果
* EntryParameter :  
                   cachebuf:用户索引表， 
* ReturnValue    : 0:成功、非0:失败
**************************************************************************************/
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_del_Allcard_data(cache_card_t *cachebuf)
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_del_Allcard_data(cache_card_t *cachebuf)
#else
COMM_RET db_del_Allcard_data(/*cache_card_t*/db_card_t *cachebuf)
#endif
#endif
{
    unused(cachebuf);
    #if (TINYDB_CARD_DEBUG)
    // int errNum = 0;
    #endif
#if (TINYDB_CARD_DEBUG)
    UM_DEBUG("%s -----> cards.db: %s\r\n",__func__, DEFAULT_CARDDB_WR_FILENAME);
#endif
    if (!file_clock()) {
        return ERROR_DB;
    }
    if(s_cardsfile > 0)
    {
        UM_DEBUG("s_cardsfile is not null! L---%u\r\n",__LINE__);
        s_cardfile_close();
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WB);  
    if (s_cardsfile < 0)
    {
        #if (TINYDB_CARD_DEBUG)
        // errNum = errno;
        // UM_DEBUG("errNum:%d, reason:%s  L---%u\r\n",errNum,strerror(errNum),__LINE__);
        UM_DEBUG("%s---- open file cards.db error! L---%d\r\n",__func__,__LINE__);
        #endif
        int ret = um_fs_delete(DEFAULT_CARDDB_WR_FILENAME);
        if(ret != 0)
        {
            #if (TINYDB_CARD_DEBUG)
            // errNum = errno;
            // UM_DEBUG("errNum:%d, reason:%s  L---%u\r\n",errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- um_fs_delete file cards.db error! , L---%d\r\n",__func__,__LINE__);
            #endif
            file_unclock();
            return ERROR_DB;
        }
        else
        {
            UM_DEBUG("%s---- um_fs_delete file cards.db success! L----%d\r\n",__func__, __LINE__);
            s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WB);  
            if (s_cardsfile < 0)
            {            
                #if (TINYDB_CARD_DEBUG)
                // errNum = errno;
                // UM_DEBUG("errNum:%d, reason:%s  L---%u\r\n",errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- open file cards.db error! L---%d\r\n",__func__,__LINE__);
                #endif
                file_unclock();
                return ERROR_DB;
            }
        }  
    } 
    // db_dev_info_get()->card_count = 0;
    g_status->card_count = 0;
#if (!ENABLE_FILES_NOCACHE)
    #if (CARDS_CACHE_INDEX)
    if(cachebuf)
        memset(cachebuf, 0, CARDS_MAX * sizeof(db_card_t));
    #else
    if(cachebuf)
        memset(cachebuf, 0, CARDS_MAX * sizeof(db_card_t));
    #endif
#endif
#if (ENABLE_CHECK_TABLE_HEADER)   
    init_table_header(s_cardsfile, DEFAULT_CARDDB_WR_FILENAME, sizeof(DEFAULT_CARDDB_WR_FILENAME), sizeof(db_card_t), false);
#endif 
    s_cardfile_close();
    file_unclock();
    tinysyscfg_savecfg(&g_syscfg);
    return ERROR_OK;
}
void cards_init(void)
{
#if 0
    if (um_fs_exist(DEFAULT_CARDDB_WR_FILENAME) == 1) //文件已存在
    {
        UM_DEBUG("filename:%s,existed\r\n", DEFAULT_CARDDB_WR_FILENAME);
        int file_size = um_fs_filesize(DEFAULT_CARDDB_WR_FILENAME);
        if(file_size < 0)
        {
            UM_DEBUG("get card file size fail.\r\n");
            s_cardfile_close();
            return;
        }
        #if (ENABLE_CHECK_TABLE_HEADER)
        g_status->card_count = (file_size-sizeof(db_table_t))/sizeof(db_card_t);
        #else
        g_status->card_count = file_size/sizeof(db_card_t);
        #endif
        UM_DEBUG("success get filename:%s,file_size:%d, g_status->card_count:%d\n", DEFAULT_CARDDB_WR_FILENAME , file_size, g_status->card_count);
        return ;
    }
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
    if (s_cardsfile < 0)
    {
        UM_DEBUG("%s,um_fs_open faile! L---[%d]\r\n",__func__, __LINE__);
        s_cardfile_close();
        return ;
    }
    int file_size = um_fs_filesize(DEFAULT_CARDDB_WR_FILENAME);
    if(file_size < 0)
    {
        UM_DEBUG("get card file size fail.\r\n");
        s_cardfile_close();
        return;
    }
    #if (ENABLE_CHECK_TABLE_HEADER)
    g_status->card_count = (file_size-sizeof(db_table_t))/sizeof(db_card_t);
    #else
    g_status->card_count = file_size/sizeof(db_card_t);
    #endif
    UM_DEBUG("success get filename:%s,file_size:%d, g_status->card_count:%d\n", DEFAULT_CARDDB_WR_FILENAME , file_size, g_status->card_count);
#endif
    // int close_result = um_fs_close(s_cardsfile);
    // if(close_result < 0)
    //     UM_DEBUG("um_fs_close fail!L---[%d]\r\n", __LINE__);
#if 1
    s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_WRB/*UM_FS_ABPLUS*/);
    if (s_cardsfile < 0)
    {
        UM_DEBUG("%s,um_fs_open faile! L---[%d]\r\n",__func__, __LINE__);
        s_cardfile_close();
        return ;
    }
    int file_size = um_fs_filesize(DEFAULT_CARDDB_WR_FILENAME);
    if(file_size < 0)
    {
        UM_DEBUG("get card file size fail.\r\n");
        s_cardfile_close();
        return;
    }
    UM_DEBUG("success get filename:%s,file_size:%d\n", DEFAULT_CARDDB_WR_FILENAME , file_size);
    db_card_t card1;
    do{
        // s_cardsfile = um_fs_open(DEFAULT_CARDDB_WR_FILENAME, UM_FS_RB);
        // if (s_cardsfile < 0)
        // {
        //     UM_DEBUG("um_fs_open faile! L---[%d]\r\n", __LINE__);
        //     um_fs_close(s_cardsfile);
        //     return ;
        // }
 #if (!ENABLE_FILES_NOCACHE)       
    #if (CARDS_CACHE_INDEX)
        if(cards)
            free(cards);
        cards = (cache_card_t *)malloc(CARDS_MAX * sizeof(cache_card_t));
        if (cards == NULL)
        {
            UM_DEBUG("cards malloc error! L---[%d]\r\n", __LINE__);
            s_cardfile_close();
            return ;
        }
        memset(cards, 0, CARDS_MAX * sizeof(cache_card_t));
    #else
        if(cards_buf)
            free(cards_buf);
        cards_buf = (db_card_t *)malloc(CARDS_MAX * sizeof(db_card_t));
        if (cards_buf == NULL)
        {
            UM_DEBUG("cards_buf malloc error! L---[%d]\r\n", __LINE__);
            s_cardfile_close();
            return ;
        }
        memset(cards_buf, 0, CARDS_MAX * sizeof(db_card_t));
    #endif
#endif
        for (int i = 0; i < db_dev_info_get()->max_count; i++)
        {
            int result = um_fs_read(s_cardsfile, &card1, sizeof(db_card_t));
            if((result == 0) && (((i+1)*sizeof(db_card_t)) >= (uint32_t)file_size))
            {
                UM_DEBUG("read cards file end or fail.i:%d, result:%d\n", i,result);
                break;
            }
            if ((card1.card_no != CARD_BE_DELETE) && (card1.card_no != CARD_BE_VAILD) /*&& (card1.user_id != PHONE_BE_DELETE) && (card1.user_id != PHONE_BE_VAILD)*/)
            {
            #if (!ENABLE_FILES_NOCACHE)
                #if (CARDS_CACHE_INDEX)
                cards[i].m_key = card1.card_no;
                cards[i].m_offset = (um_fs_seek(s_cardsfile, 0, UM_FS_SEEK_CUR) - sizeof(db_card_t));//(ftell(s_cardsfile) - sizeof(db_card_t));
                // UM_DEBUG("cards[%d].m_offset:%d\n", i, cards[i].m_offset);
                #else
                memcpy(&cards_buf[i], &card1, sizeof(db_card_t));
                #endif
            #endif
                g_status->card_count++;
                // UM_DEBUG("card1.card_no:%u,card1.user_id:%u", card1.card_no, card1.user_id);
            }
        }
        UM_DEBUG("%s-----> g_status->card_count:%d\r\n",__func__, g_status->card_count);
    }while(0);
#endif
    s_cardfile_close();
    UM_DEBUG("init cards file end.\n");
    return ;
}

#endif  //(CARD_DB_ENABLE)