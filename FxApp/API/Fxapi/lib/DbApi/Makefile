#
# Makefile for Db Api
#

CC=gcc
INCLUDE=-I../../include -I../base_db_api -I$(FX_INSTALL_PATH)include $(MYSQL_CFLAGS)
LIBRARY= -L./ -L/usr/local/lib -L../../common/base_db_api -L$(FX_INSTALL_PATH)lib -lcunit \
		-lCommonDbApi `mysql_config --libs_r` -lCommonLogApi -lzlog -lpthread 

OBJECTS = DatabaseBaseControl.o

#SRCS := $(wildcard *.c)
#OBJECTS := $(patsubst %.c, %.o, $(SRCS))

TARGETS = libDbApi.a

all : $(OBJECTS)
	ar -rsv $(TARGETS) $(OBJECTS)

.c.o:
	$(CC) -c $(FX_CFLAGS) -D_DB_MYSQL $(INCLUDE) $< -o $@

test: all

install:
	install -c -d $(FX_INSTALL_PATH)include
	install -c -p *.h $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)lib 

clean : 
	rm -f $(TARGETS) $(OBJECTS)