#
# Makefile for project version 0.1.0
#

CC=gcc 

INCLUDE=-I../common/include -I/usr/include/libxml2 -I/usr/include/mysql -I$(FX_INSTALL_PATH)include -I$(FX_INSTALL_PATH)include/librabbitmq
LIBRARY=-L./ -L/usr/local/lib -L$(FX_INSTALL_PATH)lib -lcallcentermq -lCommonBaseMq -lCommonBaseTimer -lCommonBaseRbTree -lDbEncapApi -lAesCryptoApi -lTheadPool -lCommonHashTable -lCommonBaseCommChannel \
		    -lCommonDbApi -lDbApi -lLogApi -lConfigApi -lrabbitmq -lssl -lcrypto `mysql_config --libs_r` -ljson-c $(MYSQL_LIB) -lzlog -lpthread -lRedisApi -lCommonRedisApi -lhiredis -luuid -lrt

SRCS := $(wildcard *.c)
OBJECTS := $(patsubst %.c, %.o, $(SRCS))

TARGET = ccmsManager

all : $(TARGET)

$(TARGET) : $(OBJECTS)
	$(CC) -o $(TARGET) $(OBJECTS) $(LIBRARY) $(INCLUDE)

.c.o:
	$(CC) $(FX_CFLAGS) -c -D_DB_MYSQL $(INCLUDE) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)bin
	install -c -p $(TARGET) $(FX_INSTALL_PATH)bin

clean :
	rm -f $(TARGET) $(OBJECTS)
