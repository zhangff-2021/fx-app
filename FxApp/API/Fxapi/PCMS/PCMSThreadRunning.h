
#ifndef __PCMS_RUNNING_THREAD_POOL_H__
#define __PCMS_RUNNING_THREAD_POOL_H__


int PCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int PCMSThreadRuningFree(int thread_index, char *thread_data);

#endif
