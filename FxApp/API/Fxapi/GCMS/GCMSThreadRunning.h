
#ifndef __GCMS_RUNNING_THREAD_POOL_H__
#define __GCMS_RUNNING_THREAD_POOL_H__


int GCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int GCMSThreadRuningFree(int thread_index, char *thread_data);

#endif
