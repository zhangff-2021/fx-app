#ifndef __ACMS_THREAD_POOL_H__
#define __ACMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __ACMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} ACMSThreadPoolParaNode;

typedef struct __ACMS_thread_pool_para__
{
    ACMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} ACMSThreadPoolPara;

int ACMS_thread_pool_init(void *fun_ptr, void *free_callback);
int ACMS_get_new_thread(int *t_index);
int ACMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int ACMS_thread_pool_destroy();

#endif
