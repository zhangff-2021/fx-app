#
# makefile for Redis api to create static lib
#
CC = gcc
CFLAGS= -g -Wall -fPIC

LIB_SRC = $(wildcard *.c)
LIB_OBJ = $(patsubst %.c, %.o, $(LIB_SRC))

INCLUDE=-I../include -I../../base_redis_api -I$(FX_INSTALL_PATH)include $(MYSQL_CFLAGS)
LIBRARY= -L./ -L/usr/local/lib -L../../common/base_redis_api -L$(FX_INSTALL_PATH)lib -lcunit -lRedisApi -lhiredis -lLogApi -lzlog -lpthread 

TARGET = libRedisApi.a

$(TARGET): $(LIB_OBJ)
	ar rsc -o $@ $^

.c.o:
	$(CC) -c -o $@ $^ $(INCLUDE) $(CFLAGS)

install:
	install -c -d $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib/
	install -c -p $(TARGET) $(FX_INSTALL_PATH)lib/
	install -c -p *.h $(FX_INSTALL_PATH)include/

clean:
	rm -f $(LIB_OBJ) $(TARGET)
