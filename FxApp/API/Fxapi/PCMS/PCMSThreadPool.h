#ifndef __PCMS_THREAD_POOL_H__
#define __PCMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __PCMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} PCMSThreadPoolParaNode;

typedef struct __PCMS_thread_pool_para__
{
    PCMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} PCMSThreadPoolPara;

int PCMS_thread_pool_init(void *fun_ptr, void *free_callback);
int PCMS_get_new_thread(int *t_index);
int PCMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int PCMS_thread_pool_destroy();

#endif
