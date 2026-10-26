
#ifndef __ACMS_RUNNING_THREAD_POOL_H__
#define __ACMS_RUNNING_THREAD_POOL_H__


int ACMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int ACMSThreadRuningFree(int thread_index, char *thread_data);

#endif
