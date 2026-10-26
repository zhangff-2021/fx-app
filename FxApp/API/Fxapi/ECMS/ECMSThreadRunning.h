
#ifndef __ECMS_RUNNING_THREAD_POOL_H__
#define __ECMS_RUNNING_THREAD_POOL_H__


int ECMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int ECMSThreadRuningFree(int thread_index, char *thread_data);

#endif
