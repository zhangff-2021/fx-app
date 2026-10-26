#
# Makefile
# 


CC=gcc
INCLUDE=-I../include -I/usr/include/libxml2 -I$(FX_INSTALL_PATH)include 
LIBRARY=-L./ -L/usr/local/lib -L$(FX_INSTALL_PATH)lib -lCommonDbApi -lDbApi -lLogApi -lConfigApi \
		-ljson-c -lcrypto -lrt `mysql_config --libs_r` -ljson-c $(MYSQL_LIB) -lzlog

MONITOR_OBJECTS = monitor.o monitor_module.o

MONITOR_TARGET = monitor

TARGETS = $(MONITOR_TARGET)

all : $(TARGETS)

$(MONITOR_TARGET) : $(MONITOR_OBJECTS)
	$(CC) -o $(MONITOR_TARGET) $(MONITOR_OBJECTS) $(INCLUDE) $(LIBRARY)

.c.o:
	$(CC) $(FX_CFLAGS) -c -D_DB_MYSQL $(INCLUDE) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)bin
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)bin

clean : 
	rm -f $(TARGETS) $(MONITOR_OBJECTS)
