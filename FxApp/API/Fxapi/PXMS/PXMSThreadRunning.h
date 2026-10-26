
#ifndef __PXMS_RUNNING_THREAD_POOL_H__
#define __PXMS_RUNNING_THREAD_POOL_H__


int PXMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int PXMSThreadRuningFree(int thread_index, char *thread_data);

#endif
