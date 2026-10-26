#ifndef __CIMS_THREAD_POOL_H__
#define __CIMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __CIMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} CIMSThreadPoolParaNode;

typedef struct __CIMS_thread_pool_para__
{
    CIMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} CIMSThreadPoolPara;

int CIMS_thread_pool_init(void *fun_ptr, void *free_callback);
int CIMS_get_new_thread(int *t_index);
int CIMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int CIMS_thread_pool_destroy();

#endif
