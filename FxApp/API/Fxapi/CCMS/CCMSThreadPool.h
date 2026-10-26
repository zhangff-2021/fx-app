#ifndef __CCMS_THREAD_POOL_H__
#define __CCMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __CCMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} CCMSThreadPoolParaNode;

typedef struct __CCMS_thread_pool_para__
{
    CCMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} CCMSThreadPoolPara;

int CCMS_thread_pool_init(void *fun_ptr, void *free_callback);
int CCMS_get_new_thread(int *t_index);
int CCMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int CCMS_thread_pool_destroy();

#endif
