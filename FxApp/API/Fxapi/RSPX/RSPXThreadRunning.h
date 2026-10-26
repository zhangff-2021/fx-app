
#ifndef __RSPX_RUNNING_THREAD_POOL_H__
#define __RSPX_RUNNING_THREAD_POOL_H__


int RSPXThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data);

int RSPXThreadRuningFree(int thread_index, char *thread_data);

#endif
