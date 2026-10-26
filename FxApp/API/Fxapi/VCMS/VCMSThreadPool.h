#ifndef __VCMS_THREAD_POOL_H__
#define __VCMS_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __VCMS_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} VCMSThreadPoolParaNode;

typedef struct __VCMS_thread_pool_para__
{
    VCMSThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} VCMSThreadPoolPara;

int VCMS_thread_pool_init(void *fun_ptr, void *free_callback);
int VCMS_get_new_thread(int *t_index);
int VCMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int VCMS_thread_pool_destroy();

#endif
