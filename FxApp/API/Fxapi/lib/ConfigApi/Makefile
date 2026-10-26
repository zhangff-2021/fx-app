#
# makefile for config api to create static lib libConfigApi.a 
#
CC=gcc
SRC=ConfigApi
LIBNAME=lib$(SRC)
STLIBNAME=$(LIBNAME).a
OBJECT=$(SRC).o
INCLUDE=-I../../include -I/usr/local/include -I$(FX_INSTALL_PATH)include
LIBRARY=-L./ -L/usr/local/lib -L$(FX_INSTALL_PATH)lib

all: $(STLIBNAME)

$(STLIBNAME):$(OBJECT)
	ar -rsv $(STLIBNAME) $(OBJECT)

$(OBJECT) : $(SRC).h
	$(CC) -O -Werror -g -c -D_DB_MYSQL -fPIC $(SRC).c $(INCLUDE)

install:
	install -c -d $(FX_INSTALL_PATH)include
	install -c -p *.h $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib
	install -c -p $(STLIBNAME) $(FX_INSTALL_PATH)lib 

clean :
	rm -f $(OBJECT) $(TEST) $(STLIBNAME)
