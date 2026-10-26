
#ifndef __CIMS_RUNNING_THREAD_POOL_H__
#define __CIMS_RUNNING_THREAD_POOL_H__


int CIMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int CIMSThreadRuningFree(int thread_index, char *thread_data);

#endif
