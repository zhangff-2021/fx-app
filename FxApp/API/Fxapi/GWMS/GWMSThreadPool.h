#ifndef __GWMS_THREAD_POOL_H__
#define __GWMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __GWMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} GWMSThreadPoolParaNode;

typedef struct __GWMS_thread_pool_para__
{
    GWMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} GWMSThreadPoolPara;

int GWMS_thread_pool_init(void *fun_ptr, void *free_callback);
int GWMS_get_new_thread(int *t_index);
int GWMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int GWMS_thread_pool_destroy();

#endif
