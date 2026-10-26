#
# Makefile
#

CC=gcc
INCLUDE=-I../include -I$(FX_INSTALL_PATH)include $(MYSQL_CFLAGS) -I/usr/include/libxml2 -I/usr/include/apache2 -I/usr/include/apr-1.0 -I/usr/include/httpd -I/usr/include/apr-1
LIBRARY= -L./ -L/usr/local/lib -L../../common/BaseDbApi -L$(FX_INSTALL_PATH)lib $(MYSQL_LIB) -lxml2 -lcunit -lCommonDbApi -lDbApi -lCommonHttpClientApi -ljson -lLogApi -lzlog -lpthread 

OBJECTS = mod_base_api.o
TARGETS = libModBaseApi.a

TEST_TARGETS = 
       
all : $(OBJECTS)
	ar -rsv $(TARGETS) $(OBJECTS)

.c.o:
	$(CC) -c $(FX_CFLAGS) -D_DB_MYSQL -fPIC $(INCLUDE) $< -o $@

test: all $(TEST_TARGETS)

install:
	install -c -d $(FX_INSTALL_PATH)include
	install -c -p *.h $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)lib 

clean : 
	rm -f $(TARGETS) $(OBJECTS)
	rm -f $(TEST_TARGETS)
