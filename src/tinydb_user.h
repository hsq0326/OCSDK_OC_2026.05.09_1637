#ifndef __TINYDB_USER_H__
#define __TINYDB_USER_H__

#ifdef __cplusplus
extern "C" {
#endif
#include "stdbool.h"
#include "stdint.h"
#include "device_config.h"
#include "db.h"

#define TINYDB_USE_CACHE_INDEX 1
#define TPGID_BE_DELETE 0x00
#define TPGID_BE_VAILD 0xff

#define PHONE_BE_DELETE 0x00
#define PHONE_BE_VAILD 0xffffffff

#define CARD_BE_DELETE 0x00
#define CARD_BE_VAILD 0xffffffff


    typedef struct __cache_card_t__
    {
        uint32_t m_key;    //主键
        uint32_t m_offset; //文件流指针
    } GCC_PACKED cache_card_t;

    typedef struct
    {
        uint32_t m_key;    //主键
        uint32_t password_key;
        uint32_t m_offset; //文件流指针
    } GCC_PACKED pair_t;

    typedef struct __cache_buf_t__
    {
        pair_t m_pair;
        // uint32_t m_count;
    } GCC_PACKED cache_buf_t;

    //用户表
    typedef struct __db_user_t__
    {
        uint32_t user_id;                 //用户识别号
        uint8_t TpgID[8];                 //时间策略ID/*最高位表示disable，时间策略最多支持7个时间策略*/
       
        uint32_t m_start_time;             //开始有效时间 20100101表示2010年1-1
        uint32_t m_stop_time;              //失效时间
        // uint8_t access;                  //门权限，最大支持到16个门
        uint8_t PassageMode;               //通行模式  允许通行 -> 1   不允许通行 - > 0  
        uint32_t password;                 // 用户个人密码（长度，4到8位）
        uint8_t disable;                   //禁用用户/黑名单用户， （0 有效， 1 禁用，默认值0)
    } GCC_PACKED db_user_t;

    //卡表
    typedef struct __db_card_t__
    {
        uint32_t user_id; //用户识别号
        uint32_t card_no; //卡号
        // uint8_t status;  //失效启用时间
    } GCC_PACKED db_card_t;

    //时间策略表
    typedef struct __db_user_time_t__
    {
        uint8_t TpgID;         //时间策略ID
        uint8_t PassageMode;   //通过模式   0：不允许通行   1：允许通行
        uint8_t TimeMode;      //时间模式， 0：按日期  1：按星期  2:按区间
        uint8_t WeekDays[7];   //星期值，当timemode为1时生效， "1，2，3"代表周一，周二，周三
        uint32_t StartDate;    //开始日期，当timemode为0时生效，   YYYY-MM-DD//以时间戳方式存储   uint32_t
        uint32_t EndDate;      //结束日期，当timemode为0时生效，   YYYY-MM-DD//以时间戳方式存储   uint32_t
        uint16_t StartTime1;    //转为uint16_t
        uint16_t EndTime1;      //
        uint16_t StartTime2;    //
        uint16_t EndTime2;      //
        uint16_t StartTime3;    //
        uint16_t EndTime3;      //
        uint8_t ApplyAllUsers; //是否适用于所有用户
    } GCC_PACKED db_user_time_t;
    typedef struct __db_table_t__
    {
        uint32_t version;             // 表结构版本
        uint32_t table_structure_len; // 表结构大小
        char  start_flag[12];         // 表起始标志
        char  name[32];               // 表名
    } GCC_PACKED db_table_t;

bool db_find_user(uint32_t id, db_user_t *user, cache_buf_t *cachebuf);
bool db_find_password(uint32_t password_number, db_user_t *user, cache_buf_t *cachebuf);
COMM_RET db_add_user(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf);
COMM_RET db_del_user(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf);
COMM_RET db_del_Alluser_data(cache_buf_t *cachebuf);
void users_init(void);

void tiny_db_user_time_init(void);
int32_t db_find_user_time_bytpdid(uint8_t id, db_user_time_t *user_time, cache_buf_t *cachebuf, int filefd);
COMM_RET db_add_user_time(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf);
// COMM_RET db_del_all_user_time(const db_user_time_t *user_time_data,cache_buf_t *cachebuf);
COMM_RET db_del_Alluser_time(cache_buf_t *cachebuf);
COMM_RET db_del_user_time(bool add, bool netorder, uint32_t id, const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf);
uint8_t db_find_user_time(uint8_t *id, db_user_time_t *user_time, cache_buf_t *cachebuf);
int db_find_all_user_time(db_user_time_t *user_time, cache_buf_t *cachebuf);
int db_find_all_user_data_by_userid(uint32_t id, db_user_t *user, cache_buf_t *cachebuf);
int seek_TPDID_index(uint8_t *TpgID);
COMM_RET db_del_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf);
COMM_RET db_del_user_time_passage_group_t(const db_user_time_t *user_time_data, uint32_t size, cache_buf_t *cachebuf);
COMM_RET db_add_user_time_passage_group(bool add, bool netorder, uint32_t id, const db_user_t *user_data, uint32_t size, cache_buf_t *cachebuf);

void check_time_passage(uint32_t card, uint32_t user_id, bool mode);
void Check_Real_Time(void);
void real_time_create_queue(void);
void Real_time_event(bool mode);
uint32_t Real_time_event_wait(void);

void cards_init(void);
#if (CARDS_CACHE_INDEX)
bool db_find_card(uint32_t id, db_card_t *card, cache_card_t *cachebuf);
#else
bool db_find_card(uint32_t id, db_card_t *card, /*cache_card_t*/db_card_t *cachebuf);
#endif
#if (CARDS_CACHE_INDEX)
bool db_find_card_byuserid(uint32_t id, db_card_t *card, cache_card_t *cachebuf);
#else
bool db_find_card_byuserid(uint32_t id, db_card_t *card, db_card_t *cachebuf);
#endif
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t*cachebuf);
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t*cachebuf);
#else
COMM_RET db_add_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, /*cache_card_t*/db_card_t *cachebuf);
#endif
#endif
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf);
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, cache_card_t *cachebuf);
#else
COMM_RET db_del_card_MQTT(bool add, bool netorder, uint32_t id, const db_card_t *card_data, uint32_t size, /*cache_card_t*/db_card_t *cachebuf);
#endif
#endif
#if (ENABLE_FILES_NOCACHE)
COMM_RET db_del_Allcard_data(cache_card_t *cachebuf);
#else
#if (CARDS_CACHE_INDEX)
COMM_RET db_del_Allcard_data(cache_card_t *cachebuf);
#else
COMM_RET db_del_Allcard_data(/*cache_card_t*/db_card_t *cachebuf);
#endif
#endif
// bool g_findcard(uint32_t card);

#ifdef __cplusplus
}
#endif

#endif
