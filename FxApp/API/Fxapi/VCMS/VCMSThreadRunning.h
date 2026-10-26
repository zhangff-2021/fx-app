
#ifndef __VCMS_RUNNING_THREAD_POOL_H__
#define __VCMS_RUNNING_THREAD_POOL_H__


int VCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int VCMSThreadRuningFree(int thread_index, char *thread_data);

#endif
