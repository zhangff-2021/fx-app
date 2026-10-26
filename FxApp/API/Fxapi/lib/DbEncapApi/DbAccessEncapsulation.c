/*
 *  DbAccessEncapsulation.c
 */
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "DbAccessEncapsulation.h"

#define DB_SERVER_ID_PATH_DEFAULT   "/usr/local/FxDev/comm"
#define DB_SERVER_ID_PATH_ENV_NAME  "DB_SERVER_ID_PATH"
#define DB_SERVER_ID_PATH_GET_INTERVAL  300
static char CrServerIdPath[256] = {0};
static pthread_mutex_t server_id_mutex = PTHREAD_MUTEX_INITIALIZER;

static inline int GetServerIdPath()
{
    char *path_env = getenv(DB_SERVER_ID_PATH_ENV_NAME);
    if(path_env)
    {
        Fx_strncpy(CrServerIdPath, path_env, 256);
    }
    else
    {
        strcpy(CrServerIdPath, DB_SERVER_ID_PATH_DEFAULT);
    }
    return 0;
}

int CrCreatServerId(int index, char* serverid, int len, BOOL refresh_path)
{
    time_t cur_time;
    static time_t last_server_id_get_time = 0;
    
    if(NULL == serverid)
    {
        printf("NULL == serverid \n");
        return -1;
    }

    pthread_mutex_lock(&server_id_mutex);

    cur_time = time(NULL);
    if(CrServerIdPath[0] == '\0')
    {
        GetServerIdPath();
        last_server_id_get_time = cur_time;
    }
    else if(refresh_path)
    {
        if(cur_time - last_server_id_get_time > DB_SERVER_ID_PATH_GET_INTERVAL)
        {
            GetServerIdPath();
            last_server_id_get_time = cur_time;
        }
    }
    snprintf(serverid, len, "%s/DbAccessServer_%02d", CrServerIdPath, index);
    
    pthread_mutex_unlock(&server_id_mutex);
    return 0;
}


