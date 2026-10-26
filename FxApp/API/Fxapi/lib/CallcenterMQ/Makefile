CC = gcc
CFLAGS= -g -Wall

LIB_SRC = $(wildcard *.c)
LIB_OBJ = $(patsubst %.c, %.o, $(LIB_SRC))


INCLUDE  = -I$(FX_INSTALL_PATH)include -I$(FX_INSTALL_PATH)include/librabbitmq
LIB_PATH = $(FX_INSTALL_PATH)lib
LINK_LIBS = -L$(LIB_PATH) -lCommonBaseMq -lrabbitmq

TARGET = libcallcentermq.a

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

