#ifndef __PXMS_THREAD_POOL_H__
#define __PXMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __PXMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} PXMSThreadPoolParaNode;

typedef struct __PXMS_thread_pool_para__
{
    PXMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} PXMSThreadPoolPara;

int PXMS_thread_pool_init(void *fun_ptr, void *free_callback);
int PXMS_get_new_thread(int *t_index);
int PXMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int PXMS_thread_pool_destroy();

#endif
