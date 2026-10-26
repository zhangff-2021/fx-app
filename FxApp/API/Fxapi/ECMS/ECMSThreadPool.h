#ifndef __ECMS_THREAD_POOL_H__
#define __ECMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __ECMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} ECMSThreadPoolParaNode;

typedef struct __ECMS_thread_pool_para__
{
    ECMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} ECMSThreadPoolPara;

int ECMS_thread_pool_init(void *fun_ptr, void *free_callback);
int ECMS_get_new_thread(int *t_index);
int ECMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int ECMS_thread_pool_destroy();

#endif
