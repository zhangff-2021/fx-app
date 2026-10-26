#ifndef __GCMS_THREAD_POOL_H__
#define __GCMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __GCMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} GCMSThreadPoolParaNode;

typedef struct __GCMS_thread_pool_para__
{
    GCMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} GCMSThreadPoolPara;

int GCMS_thread_pool_init(void *fun_ptr, void *free_callback);
int GCMS_get_new_thread(int *t_index);
int GCMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int GCMS_thread_pool_destroy();

#endif
