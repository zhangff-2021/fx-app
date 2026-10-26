#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include <errno.h>

#include "task_queue.h"


int msg_queue_init(msg_queue_t *msg_queue)
{
    if(msg_queue == NULL)
    {
        return MSG_INVALID;
    }

    int i            = 0;
    msg_queue->head  = 0;
    msg_queue->tail  = 0;
    msg_queue->size  = 0;
    if ((msg_queue->queue = TASK_QUEUE_MALLOC(sizeof(msg_t *) * MAX_QUEUE_LENGTH)) == NULL)
    {
        printf("fatal error, malloc fail\n");
        return MSG_NO_MEM;
    }
    // memset(msg_queue->queue, 0, sizeof(sizeof(msg_t) * MAX_QUEUE_LENGTH));
    for(i = 0; i < MAX_QUEUE_LENGTH; i++)
    {
        msg_queue->queue[i] = NULL;
    }

    pthread_mutex_init(&msg_queue->mutex, NULL);
    pthread_cond_init(&msg_queue->read_wait, NULL);
    pthread_cond_init(&msg_queue->write_wait, NULL);

    return MSG_SUCCESS;
}

void msg_queue_destroy(msg_queue_t *msg_queue)
{
    if(msg_queue == NULL)
    {
        return;
    }

    if (msg_queue->head != msg_queue->tail)
        printf("Warning: destroy msg queue, but have data in queue!\n");
    
    TASK_QUEUE_FREE(msg_queue->queue);
    pthread_mutex_destroy(&msg_queue->mutex);
    pthread_cond_destroy(&msg_queue->read_wait);
    pthread_cond_destroy(&msg_queue->write_wait);

    //TASK_QUEUE_FREE(msg_queue);
}

int msg_queue_enque(msg_queue_t *msg_queue, msg_t *msg)
{
    if(msg_queue == NULL || msg == NULL)
    {
        return MSG_INVALID;
    }

    pthread_mutex_lock(&msg_queue->mutex);
    if (TASK_QUEUE_FULL(msg_queue))
        pthread_cond_wait(&msg_queue->write_wait, &msg_queue->mutex);

    msg_queue->queue[msg_queue->tail] = msg;
    // memcpy(&msg_queue->queue[msg_queue->tail], msg, sizeof(msg_t));
    msg_queue->tail = (msg_queue->tail + 1) % MAX_QUEUE_LENGTH;

    if (TASK_QUEUE_EMPTY(msg_queue))
        pthread_cond_signal(&msg_queue->read_wait);
    msg_queue->size += 1;
    pthread_mutex_unlock(&msg_queue->mutex);

    return MSG_SUCCESS;
}

int msg_queue_deque(msg_queue_t *msg_queue, msg_t **msg)
{
    struct timespec now;
    int ret = 0;
    if(msg_queue == NULL || msg == NULL)
    {
        return MSG_INVALID;
    }

    pthread_mutex_lock(&msg_queue->mutex);
    clock_gettime(CLOCK_REALTIME, &now);
    now.tv_sec += 1;
    if (TASK_QUEUE_EMPTY(msg_queue))
    {
        //pthread_cond_wait(&msg_queue->read_wait, &msg_queue->mutex);
        ret = pthread_cond_timedwait(&msg_queue->read_wait, &msg_queue->mutex, &now);
        if (ret == ETIMEDOUT)
        {
            pthread_mutex_unlock(&msg_queue->mutex);
            return MSG_TIMEOUT;
        }
    }

    *msg = msg_queue->queue[msg_queue->head];
    // memcpy(msg, &msg_queue->queue[msg_queue->head], sizeof(msg_t));
    msg_queue->head = (msg_queue->head + 1) % MAX_QUEUE_LENGTH;
    if (TASK_QUEUE_FULL(msg_queue))
        pthread_cond_signal(&msg_queue->write_wait);
    msg_queue->size -= 1;
    
    pthread_mutex_unlock(&msg_queue->mutex);

    return MSG_SUCCESS;
}

