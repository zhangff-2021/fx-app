#
# makefile for log api to create static lib libAesCryptoApi.a
#
CC=gcc
SRC=AesCryptoApi
LIBNAME=lib$(SRC)
STLIBNAME=$(LIBNAME).a
OBJECT=$(SRC).o
TEST=FXAesCrypto_test
INCLUDE=-I../../include -I/usr/local/include -I$(FX_INSTALL_PATH)include
LIBRARY=-L./ -L/usr/local/lib -L$(FX_INSTALL_PATH)lib

all: $(STLIBNAME)

$(STLIBNAME):$(OBJECT)
	ar -rsv $(STLIBNAME) $(OBJECT)

$(OBJECT) : $(SRC).h
	$(CC) -O -Werror -g -c -fPIC $(SRC).c $(INCLUDE)

install:
	install -c -d $(FX_INSTALL_PATH)include
	install -c -p *.h $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib
	install -c -p $(STLIBNAME) $(FX_INSTALL_PATH)lib 

test:
	$(CC) -g -o $(TEST) $(TEST).c $(INCLUDE) $(LIBRARY) -l$(SRC) -lzlog -lpthread
clean :
	rm -f $(OBJECT) $(TEST) $(STLIBNAME)
