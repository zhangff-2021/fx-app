
#ifndef __CCMS_RUNNING_THREAD_POOL_H__
#define __CCMS_RUNNING_THREAD_POOL_H__


int CCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int CCMSThreadRuningFree(int thread_index, char *thread_data);

#endif
