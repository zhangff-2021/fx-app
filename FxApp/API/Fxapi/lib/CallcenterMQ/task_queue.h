#ifndef __TASK_QUEUE_H
#define __TASK_QUEUE_H

#include <pthread.h>
#include "mq_interface.h"


//#define CALLCENTER_MQ_PRINT(fmt, ...) MQ_LIB_PRINT(fmt, ##__VA_ARGS__)


#define TASK_QUEUE_FREE(x) {if (x) {free(x); x = NULL;}}
#define TASK_QUEUE_MALLOC(s) malloc(s)

#define MAX_LEN_128      128
#define MAX_LEN_1024     1024
#define MAX_LEN_2048     2048
#define MAX_LEN_4096     4096
#define MAX_QUEUE_LENGTH 1024

#define MSG_FAILURE      -1
#define MSG_SUCCESS       0
#define MSG_INVALID       1
#define MSG_NO_MEM        2
#define MSG_TIMEOUT       3

typedef struct msg_s
{
    int type;
    char msg_to[MAX_LEN_128];
    char msg_from[MAX_LEN_128];
    char msg_key[MAX_LEN_128];
    char msg_buf[MAX_LEN_4096];
} msg_t;

typedef struct msg_queue_s
{
    int   head;
    int   tail;
    int   size;
    msg_t **queue;

    pthread_mutex_t mutex;
    pthread_cond_t  read_wait;
    pthread_cond_t  write_wait;
} msg_queue_t;

#define TASK_QUEUE_FULL(q)  (q->size == MAX_QUEUE_LENGTH)
#define TASK_QUEUE_EMPTY(q) (q->size == 0)

int  msg_queue_init(msg_queue_t *msg_queue);

void msg_queue_destroy(msg_queue_t *msg_queue);

int  msg_queue_enque(msg_queue_t *msg_queue, msg_t *msg);

int  msg_queue_deque(msg_queue_t *msg_queue, msg_t **msg);

#endif
