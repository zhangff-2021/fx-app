/*
 *  Common Hash Table implementaion: hash_table.c
 */
#include <pthread.h>
#include <time.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include "hash_list.h"
#include "hash_table.h"

typedef struct 
{
    struct list_head        e;
    time_t                  touch_time;
    time_t                  aging_time;
    time_t                  timer_base_time;
    time_t                  timer_interval;
    char                    data[0];
} COMMON_HASH_LIST_ENTRY;

typedef struct
{
    struct list_head        head;
    pthread_mutex_t         mutex;
    int                     count;
} COMMON_HASH_LIST_HEADER;

typedef struct
{
    BOOL                    isUsed;
    int                     data_length;
    int                     hash_length;
    int                     aging_time;
    COMMON_HASH_LIST_HEADER *hash_list;
    HashEntryCallBack       call_back;
    timer_t                 poll_timer;
    struct sigevent         timer_event;
} COMMON_HASH_TABLE_HEADER;

#define COMMON_HASH_ENTRY_POLL_TIME 60

static COMMON_HASH_TABLE_HEADER hash_tables[MAX_HASH_TABLE_NUM];
static pthread_mutex_t global_mutex = PTHREAD_MUTEX_INITIALIZER;
static BOOL isInitialized = FALSE;

static inline COMMON_HASH_LIST_ENTRY *GetHashListEntry(int index, int h, char *index_data)
{
    COMMON_HASH_LIST_ENTRY *entry = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    list_for_each_entry(entry, &hash_tables[index].hash_list[h].head, e)
    {
        if(0 == hash_tables[index].call_back.data_match_func(entry->data, index_data)) 
        {
            // entry->touch_time = time(NULL);
            node = entry;
            break;
        }
    }
    return node;
}

static inline void FreeHashListEntry(int index, COMMON_HASH_LIST_ENTRY *node)
{
    if(node)
    {
        if(hash_tables[index].call_back.data_free_func != NULL)
            hash_tables[index].call_back.data_free_func(node->data);
        HashFree(node);
    }
}


static void PollHashTable(union sigval value)
{
    int index = value.sival_int;
    if(index < MAX_HASH_TABLE_NUM)
    {
        COMMON_HASH_TABLE_HEADER *table = &hash_tables[index];
        int i;
        COMMON_HASH_LIST_HEADER *list = NULL;
        COMMON_HASH_LIST_ENTRY *node = NULL;
        struct list_head    *l = NULL;
        struct list_head    *head = NULL;
        time_t ctime = time(NULL);

        for(i = 0; i < table->hash_length; i++)
        {
            list = &table->hash_list[i];
            
            pthread_mutex_lock(&list->mutex);

            head = &list->head;
            l = head->next;
            while(l != head)
            {
                node = list_entry(l, COMMON_HASH_LIST_ENTRY, e);
                l = l->next;
                if(node->touch_time + node->aging_time < ctime)
                {
                    list_del(&node->e);
                    list->count--;
                    FreeHashListEntry(index, node);
                }
                else if(node->timer_interval > 0 && node->timer_base_time + node->timer_interval < ctime)
                {
                    if( 0 == table->call_back.timer_func(node->data))
                    {
                        node->timer_base_time = ctime;
                    }
                    else
                    {
                        list_del(&node->e);
                        list->count--;
                        FreeHashListEntry(index, node);
                    }
                }
            }
            
            pthread_mutex_unlock(&list->mutex);
        }
    }
}

static int CleanHashTable(int index, COMMON_HASH_TABLE_HEADER *table)
{
    if(table != NULL)
    {
        int i;
        COMMON_HASH_LIST_HEADER *list = NULL;
        COMMON_HASH_LIST_ENTRY *node = NULL;

        for(i = 0; i < table->hash_length; i++)
        {
            list = &table->hash_list[i];
            pthread_mutex_lock(&list->mutex);
            while(!list_empty(&list->head))
            {
                node = list_entry(list->head.next, COMMON_HASH_LIST_ENTRY, e);
                list_del(&node->e);
                list->count--;
                FreeHashListEntry(index, node);
            }
            pthread_mutex_unlock(&list->mutex);
        }
    }

    return 0;
}

int GetNewHashTable(HashEntryCallBack *call_back_function, int hash_bit,
                    int data_length, int aging_time, int *table_index)
{
    return GetNewHashTableWithPollTime(call_back_function, hash_bit,
                                       data_length, aging_time, table_index,
                                       COMMON_HASH_ENTRY_POLL_TIME);
}
int GetNewHashTableWithPollTime(HashEntryCallBack *call_back_function, int hash_bit,
                                int data_length, int aging_time, int *table_index,
                                int poll_time)
{
    int i, j, index = -1;
    int ret = 0;
    
    if( call_back_function == NULL ||
        call_back_function->hash_value_func == NULL ||
        call_back_function->data_match_func == NULL ||
        call_back_function->data_query_func == NULL ||
        ( call_back_function->modify_and_get_func == NULL
          && call_back_function->data_modify_func == NULL ) ||
        NULL == table_index )
    {
        return HashTableInvalidArgument;
    }
    
    pthread_mutex_lock(&global_mutex);

    if(!isInitialized)
    {
        memset((void *)hash_tables, 0, sizeof(COMMON_HASH_TABLE_HEADER)*MAX_HASH_TABLE_NUM);
        isInitialized = TRUE;
    }

    for(i=0; i<MAX_HASH_TABLE_NUM; i++)
    {
        if(!hash_tables[i].isUsed)
        {
            COMMON_HASH_TABLE_HEADER *table = &hash_tables[i];
            COMMON_HASH_LIST_HEADER *list = NULL;
            int hash_length = 1<<hash_bit;
            
            table->data_length = data_length;
            table->hash_length = hash_length;
            table->aging_time = aging_time;
            table->call_back.hash_value_func = call_back_function->hash_value_func;
            table->call_back.data_match_func = call_back_function->data_match_func;
            table->call_back.data_free_func = call_back_function->data_free_func;
            table->call_back.data_query_func = call_back_function->data_query_func;
            table->call_back.data_modify_func = call_back_function->data_modify_func;
            table->call_back.modify_and_get_func = call_back_function->modify_and_get_func;
            table->call_back.timer_func = call_back_function->timer_func;
            table->hash_list = HashMalloc(sizeof(COMMON_HASH_LIST_HEADER) * hash_length);
            if(table->hash_list == NULL)
            {
                ret = HashTableMemoryAllocFailed;
                break;
            }

            if(aging_time > 0)
            {
                struct sigevent *event = &table->timer_event;
                struct itimerspec it;  
                memset(event, 0, sizeof(struct sigevent));
                event->sigev_notify = SIGEV_THREAD;
                event->sigev_notify_function = PollHashTable;
                event->sigev_value.sival_int = i;
                ret = timer_create(CLOCK_REALTIME, event, &table->poll_timer);
                if(ret != 0)
                {
                    HashFree(table->hash_list);
                    ret = HashTableTimerCreateFailed;
                    break;
                }
                
                it.it_interval.tv_sec = poll_time;  
                it.it_interval.tv_nsec = 0;  
                it.it_value.tv_sec = poll_time;  
                it.it_value.tv_nsec = 0;  
                if( 0 != timer_settime(table->poll_timer, 0, &it, NULL))  
                {
                    HashFree(table->hash_list);
                    timer_delete(table->poll_timer);
                    ret = HashTableTimerInitFailed;
                    break;;
                }  

            }
            
            for(j=0; j<hash_length; j++)
            {
                list = &table->hash_list[j];
                memset((void *)list, 0, sizeof(COMMON_HASH_LIST_HEADER));
                INIT_LIST_HEAD(&list->head);
                ret = pthread_mutex_init(&list->mutex, NULL);
                if(ret != 0)
                {
                    HashFree(table->hash_list);
                    if(aging_time > 0)
                        timer_delete(table->poll_timer);
                    ret = HashTableMutexInitFailed;
                    break;;
                }
            }

            if(ret == 0)
            {
                table->isUsed = TRUE;
                index = i;
            }
            break;
        }
    }
    
    pthread_mutex_unlock(&global_mutex);

    if(ret == 0 && index < 0)
        ret = HashTableNoFreeTable;

    *table_index = index;
    return ret;
}

int InsertNewEntryWithTimerIntoHashTable(int index, char *key, int timer_interval,
                                         char *index_data, char *data)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if(index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key || NULL == data || NULL == index_data)
        return HashTableInvalidArgument;

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node == NULL)
    {
        node = HashMalloc(sizeof(COMMON_HASH_LIST_ENTRY) + table->data_length);
        if(node != NULL)
        {
            time_t ctime = time(NULL);
            memset(node, 0, sizeof(COMMON_HASH_LIST_ENTRY));
            node->touch_time = ctime;
            node->aging_time = table->aging_time;
            node->timer_base_time = ctime;
            node->timer_interval = timer_interval;
            memcpy(node->data, data, table->data_length);
            list_add_tail(&node->e, &list->head);
            list->count++;
        }
        else
            ret = HashTableEntryAllocFailed;
    }
    else
        ret = HashTableDuplicateEntry;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int InsertNewEntryIntoHashTable(int index, char *key, char *index_data, char *data)
{
    return InsertNewEntryWithTimerIntoHashTable(index, key, 0, index_data, data);
}

int QueryDataFromHashTable( int index, char *key, char *index_data,
                            int query_index, char *condition, char *response )
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key ||
        NULL == index_data || /*NULL == condition ||*/ NULL == response )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        ret = table->call_back.data_query_func(node->data, query_index, condition, response);
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int QueryDataAndRefreshTouchTimeFromHashTable( int index, char *key, char *index_data,
                            int query_index, char *condition, char *response )
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key ||
        NULL == index_data || /*NULL == condition ||*/ NULL == response )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->touch_time = time(NULL);
        ret = table->call_back.data_query_func(node->data, query_index, condition, response);
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable( int index, char *key, char *index_data,int timer_interval,
                            int query_index, char *condition, char *response )
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key ||
        NULL == index_data || /*NULL == condition ||*/ NULL == response )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->touch_time = time(NULL);        
        node->timer_base_time = node->touch_time;
        node->timer_interval = timer_interval;
        ret = table->call_back.data_query_func(node->data, query_index, condition, response);
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}


int ModifyHashTableData(int index, char *key, char *index_data, int modify_index, char *modify_data)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key ||
        NULL == index_data || NULL == modify_data )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    if(NULL == table->call_back.data_modify_func)
        return HashTableModifyFuncIsNull;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->touch_time = time(NULL);
        ret = table->call_back.data_modify_func(node->data, modify_index, modify_data);
        if(ret == HashTableShouldSelfFreed)
        {
            list_del(&node->e);
            list->count--;
        }
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    if(ret == HashTableShouldSelfFreed)
    {
        FreeHashListEntry(index, node);
    }

    return ret;
}

int ModifyHashTableAndGet(int index, char *key, char *index_data, int modify_index, char *modify_data, char *get_data)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key ||
        NULL == index_data || NULL == modify_data )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    if(NULL == table->call_back.modify_and_get_func)
        return HashTableModifyAndGetFuncIsNull;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->touch_time = time(NULL);
        ret = table->call_back.modify_and_get_func(node->data, modify_index, modify_data, get_data);
        if(ret == HashTableShouldSelfFreed)
        {
            list_del(&node->e);
            list->count--;
        }
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    if(ret == HashTableShouldSelfFreed)
    {
        FreeHashListEntry(index, node);
    }

    return ret;
}

int ResetTimerBaseTime(int index, char *key, char *index_data)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key || NULL == index_data )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->timer_base_time = time(NULL);
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int ModifyTimerInterval(int index, char *key, char *index_data, int timer_interval)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if( index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key || NULL == index_data )
    {
        return HashTableInvalidArgument;
    }

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        node->timer_interval = timer_interval;
    }
    else
        ret = HashTableEntryNotExisted;
    
    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int GetAllEntriesFromHashNode(int index, char *key, char **data, int *num)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if(index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key || NULL == data || NULL == num)
        return HashTableInvalidArgument;

    *data = NULL;
    *num = 0;
    
    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    if(list->count > 0)
    {
        int i;
        struct list_head *l = list->head.next;

        *data = HashMalloc(table->data_length * list->count);
        if(*data == NULL)
            ret = HashTableMemoryAllocFailed;
        else
        {
            *num = list->count;
            for(i = 0; i < list->count; i++)
            {
                node = list_entry(l, COMMON_HASH_LIST_ENTRY, e);
                memcpy((*data) + table->data_length*i, node->data, table->data_length);
                l = l->next;
            }
        }
    }

    pthread_mutex_unlock(&list->mutex);

    return ret;
}

int DeleteEntryFromHashTable(int index, char *key, char *index_data)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    COMMON_HASH_LIST_HEADER *list = NULL;
    COMMON_HASH_LIST_ENTRY *node = NULL;
    int hash = 0;
    
    if(index < 0 || index >= MAX_HASH_TABLE_NUM || NULL == key || NULL == index_data)
        return HashTableInvalidArgument;

    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    hash = table->call_back.hash_value_func(key);
    if(hash < 0 || hash >= table->hash_length)
        return HashTableInvalidHashValue;

    list = &table->hash_list[hash];

    pthread_mutex_lock(&list->mutex);

    node = GetHashListEntry(index, hash, index_data);
    if(node != NULL)
    {
        list_del(&node->e);
        list->count--;
    }

    pthread_mutex_unlock(&list->mutex);

    FreeHashListEntry(index, node);

    return ret;
}

int ReleaseHashTable(int index)
{
    int ret = 0;
    COMMON_HASH_TABLE_HEADER *table = NULL;
    
    if(index < 0 || index >= MAX_HASH_TABLE_NUM)
        return HashTableInvalidArgument;
    
    table = &hash_tables[index];
    if(!table->isUsed)
        return HashTableNotInitailized;

    CleanHashTable(index, table);

    pthread_mutex_lock(&global_mutex);

    if(table->aging_time > 0)
        timer_delete(table->poll_timer);
    HashFree(table->hash_list);
    memset((void *)table, 0, sizeof(COMMON_HASH_TABLE_HEADER));
    
    pthread_mutex_unlock(&global_mutex);

    return ret;
}

