#ifndef __RSPX_THREAD_POOL_H__
#define __RSPX_THREAD_POOL_H__

#include "BaseDefinition.h"

#define MAX_PARA_NODE_NUM 10240

typedef struct __RSPX_thread_pool_para_node__
{
    char  msgKey[MAX_BUF_LENGTH_64];
} RSPXThreadPoolParaNode;

typedef struct __RSPX_thread_pool_para__
{
    RSPXThreadPoolParaNode *node[MAX_PARA_NODE_NUM];
    int                     count;
} RSPXThreadPoolPara;

int RSPX_thread_pool_init(void *fun_ptr, void *free_callback);
int RSPX_get_new_thread(int *t_index);
int RSPX_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg);
int RSPX_thread_pool_destroy();

#endif
