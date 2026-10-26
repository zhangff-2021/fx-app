#
# makefile for httpApi to create static lib
#
CC = gcc
CFLAGS= -Wall -g

LIB_SRC = $(wildcard *.c)
LIB_OBJ = $(patsubst %.c, %.o, $(LIB_SRC))

INCLUDE  = -I$(FX_INSTALL_PATH)include
LIB_PATH = $(FX_INSTALL_PATH)lib

TARGET = libHttpApi.a

all : $(TARGET)

$(TARGET) : $(LIB_OBJ)
	ar -rsv $(TARGET) $(LIB_OBJ)

.c.o:
	$(CC) -c $(CFLAGS) -fPIC $(INCLUDE) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib/
	install -c -p $(TARGET) $(FX_INSTALL_PATH)lib/
	install -c -p *.h $(FX_INSTALL_PATH)include/

clean:
	rm -f $(LIB_OBJ) $(TARGET)
