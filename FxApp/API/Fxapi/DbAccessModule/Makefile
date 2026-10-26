#
# Makefile
#

CC=gcc 
INCLUDE=-I../common/include -I/usr/include/libxml2 -I/usr/include/mysql -I$(FX_INSTALL_PATH)include
LIBRARY=-L./ -L/usr/local/lib -L$(FX_INSTALL_PATH)lib -lDbEncapApi -lCommonBaseCommChannel -lCommonDbApi \
		-lDbApi -lLogApi -lConfigApi -lssl -lcrypto `mysql_config --libs_r` -ljson-c $(MYSQL_LIB) -lzlog -lpthread


DB_ACCESS_OBJECTS = DbAccessModule.o DbAccessThread.o DbAccessBaseControl.o
# SRCS := $(wildcard *.c)
# DB_ACCESS_OBJECTS := $(patsubst %.c, %.o, $(SRCS))

OBJECTS = $(DB_ACCESS_OBJECTS)

DB_ACCESS_TARGET = dbmsManager

TARGETS = $(DB_ACCESS_TARGET)

all : $(TARGETS)

$(DB_ACCESS_TARGET) : $(DB_ACCESS_OBJECTS)
	$(CC) -o $(DB_ACCESS_TARGET) $(DB_ACCESS_OBJECTS) $(LIBRARY)
	
.c.o:
	$(CC) $(FX_CFLAGS) -c -D_DB_MYSQL $(INCLUDE) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)bin
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)bin

clean : 
	rm -f $(TARGETS) $(OBJECTS)
