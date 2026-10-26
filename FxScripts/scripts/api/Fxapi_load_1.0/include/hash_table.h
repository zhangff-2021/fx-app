/*
 *  Common Hash Table header files: hash_table.h
 */
#ifndef __HASH_TABLE_H__
#define __HASH_TABLE_H__

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#define HashMalloc(size) malloc(size)
#define HashFree(ptr) free(ptr)
#define HashCalloc(n, size) calloc(n, size)
#define HashRealloc(ptr, size) realloc(ptr, size)
#define HashStrdup(str) strdup(str)
#define HashStrndup(str, n) strndup(str, n)

/* 每个进程最大可以建立4个Hash表 */
#define MAX_HASH_TABLE_NUM  4

typedef struct
{
    /*
     *  用于计算Hash值, 参数: 自定义key值; 返回值: hash值
     */
    int (*hash_value_func)(char *);
    /*
     *  用于查找表项, 参数1: 表中存储数据data; 参数2: 自定义索引数据;
     *  返回值: 0-匹配成功；其它-匹配失败
     */
    int (*data_match_func)(char *, char *);
    /*
     *  用于释放表项动态分配存储空间, 参数: 表中存储数据data
     */
    void (*data_free_func)(char *);
    /*
     *  用于实现表项查询, 参数1: 表中存储数据data; 参数2: 自定义查询索引
     *  参数3: 自定义查询条件; 参数4: 自定义返回数据缓冲区
     */
    int (*data_query_func)(char *, int, char *, char *);
    /*
     *  用于实现表项修改, 参数1: 表中存储数据data; 参数2: 自定义修改索引
     *  参数3: 自定义修改数据
     */
    int (*data_modify_func)(char *, int, char *);
    /*
     *  用于实现表项修改, 参数1: 表中存储数据data; 参数2: 自定义修改索引
     *  参数3: 自定义修改数据; 参数4: 自定义返回数据
     */
    int (*modify_and_get_func)(char *, int, char *, char *);
    /*
     *  用于实现定时器
     *  参数: 表中存储数据data
     */
    /*
     *  用于实现定时器
     *  参数: 表中存储数据data
     *  返回值: 0-继续超时不会释放hash节点；其它-释放hash节点
     */
    int (*timer_func)(char *);
} HashEntryCallBack;


typedef enum
{
    HashTableNoError = 0,

    /* Hash表通用错误码定义 */
    HashTableInvalidArgument,
    HashTableNotInitailized,
    HashTableInvalidHashValue,
    HashTableDuplicateEntry,
    HashTableEntryAllocFailed,
    HashTableEntryNotExisted,
    HashTableMemoryAllocFailed,
    HashTableTimerCreateFailed,
    HashTableTimerInitFailed,
    HashTableMutexInitFailed,
    HashTableNoFreeTable,
    HashTableShouldSelfFreed,
    HashTableModifyFuncIsNull,
    HashTableModifyAndGetFuncIsNull,

    /* Hash表用户自定义错误码初始值 */
    HashTableUserDefinedBaseErrorCode = 100,
} HashTableErrorCode;


/* 获取并初始化一个新的Hash表，设置回调函数，Hash长度bit值，实际数据长度，表项老化时间 */
int GetNewHashTable(HashEntryCallBack *call_back_function, int hash_bit,
                    int data_length, int aging_time, int *table_index);
int GetNewHashTableWithPollTime(HashEntryCallBack *call_back_function, int hash_bit,
                                int data_length, int aging_time, int *table_index,
                                int poll_time);
int InsertNewEntryIntoHashTable(int index, char *key, char *index_data, char *data);
int InsertNewEntryWithTimerIntoHashTable(int index, char *key, int timer_interval,
                                         char *index_data, char *data);
int QueryDataFromHashTable( int index, char *key, char *index_data,
                            int query_index, char *condition, char *response );
int QueryDataAndRefreshTouchTimeFromHashTable( int index, char *key, char *index_data,
                                                int query_index, char *condition, char *response );
int QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable( int index, char *key, char *index_data,int timer_interval,
                            int query_index, char *condition, char *response );
int ModifyHashTableData(int index, char *key, char *index_data, int modify_index, char *modify_data);
int ModifyHashTableAndGet(int index, char *key, char *index_data, int modify_index, char *modify_data, char *get_data);
int ResetTimerBaseTime(int index, char *key, char *index_data);
int ModifyTimerInterval(int index, char *key, char *index_data, int timer_interval);
int GetAllEntriesFromHashNode(int index, char *key, char **data, int *num);
int DeleteEntryFromHashTable(int index, char *key, char *index_data);
int ReleaseHashTable(int index);

#endif

