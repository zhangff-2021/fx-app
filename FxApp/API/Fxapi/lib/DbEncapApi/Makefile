#
# Makefile
#

CC=gcc
INCLUDE=-I. -I../../include -I$(FX_INSTALL_PATH)include
LIBRARY= -L./ -L/usr/local/lib -L/usr/lib/x86_64-linux-gnu -L$(FX_INSTALL_PATH)lib -lLogApi -ljson-c -lCommonBaseCommChannel -lzlog -lpthread 

OBJECTS = DbAccessEncapsulationClient.o  DbAccessEncapsulationServer.o DbAccessBaseControlEncapsulation.o DbAccessEncapsulation.o DbAccessBaseAccountEncapsulation.o
# SRCS := $(wildcard *.c)
# OBJECTS := $(patsubst %.c, %.o, $(SRCS))

TARGETS = libDbEncapApi.a

all : $(TARGETS)

$(TARGETS) : $(OBJECTS)
	ar -rsv $(TARGETS) $(OBJECTS)

.c.o:
	$(CC) -c $(FX_CFLAGS) -D_DB_MYSQL -fPIC $(INCLUDE) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)include
	install -c -p *.h $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)lib 
	
clean : 
	rm -f $(TARGETS) $(OBJECTS)
