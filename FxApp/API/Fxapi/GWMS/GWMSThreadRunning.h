
#ifndef __GWMS_RUNNING_THREAD_POOL_H__
#define __GWMS_RUNNING_THREAD_POOL_H__


int GWMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int GWMSThreadRuningFree(int thread_index, char *thread_data);

#endif
