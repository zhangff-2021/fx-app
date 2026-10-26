#ifndef __FXAPI_DB_ALARM_H__
#define __FXAPI_DB_ALARM_H__

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include "db_api.h"

typedef struct FX_alarm_info_for_db
{
    unsigned long err_time;
    int err_code;
    char err_msg[256];
} FX_ALARM_INFO_FOR_DB;

typedef struct FX_common_mes_buf_for_db
{
    long mtype;
    int mes_type;
    char mdata[1024];
} FX_COMMON_MESSAGE_BUF_FOR_DB;


static inline int alarm_msgsnd(unsigned long err_time, int err_code, char *err_msg)
{
    int snd_size = 0;
    int msgid;
    int ret;
    struct stat statbuf;
    char kfile[64];
    FX_COMMON_MESSAGE_BUF_FOR_DB buf;

    memset(&buf, 0, sizeof(FX_COMMON_MESSAGE_BUF_FOR_DB));
    memset(kfile, 0, sizeof(kfile));
    strcpy(kfile,"/usr/local/FX/comm/Alarm");
    ret = stat(kfile, &statbuf);
    if(ret < 0)
    {
        FILE *fp;
        fp=fopen(kfile, "w");
        if(fp)
        {
            fclose(fp);
            chmod(kfile,0666);
        }
        else
            return -1;
    }

    msgid = msgget(ftok(kfile, 0), 0666 | IPC_CREAT);
    if(msgid < 0)
    {
        fprintf(stderr, "msgget err,msgid[%d],",msgid);
        return -1;
    }

    buf.mtype = 1;
    snd_size += sizeof(int);

    FX_ALARM_INFO_FOR_DB *info = (FX_ALARM_INFO_FOR_DB *)buf.mdata;
    info->err_time = err_time;
    info->err_code = err_code;
    strncpy(info->err_msg, err_msg, 256);
    info->err_msg[255] = '\0';
    snd_size+= sizeof(FX_ALARM_INFO_FOR_DB) + 1;

    ret = msgsnd(msgid, (void *)&buf, snd_size, IPC_NOWAIT);
    if(ret < 0)
    {
        fprintf(stderr, "msgsnd err,msgid[%d],",msgid);
        return -1;
    }

    return 0;
}

static inline int DbExceptionCallBackFunc(unsigned long time, int db_e_type, char *err_msg)
{
    int err_code = 0;
    if(db_e_type == DB_CONNECT_EXCEPTION)
        err_code = 201;
    else
        err_code = 202;

    return alarm_msgsnd(time, err_code, err_msg);
}

#endif
