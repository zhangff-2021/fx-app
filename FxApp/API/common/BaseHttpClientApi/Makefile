#
# Makefile for http client api

CC = gcc
INCLUDE_PATH=-I$(FX_INSTALL_PATH)include -I./
LIBRARY_PATH=-L$(FX_INSTALL_PATH)lib -L./

OBJECTS = http_client_api.o
TARGETS	= libCommonHttpClientApi.a
TEST=http_client_api_test

all : $(TARGETS)

$(TARGETS) : $(OBJECTS)
	ar rc $@ $?
	ranlib $@

.c.o:
	$(CC) -c -pedantic -Wall -W -Wundef -Wno-long-long -O3 -DNDEBUG -fPIC $(INCLUDE_PATH) $(LIBRARY_PATH) $< -o $@

install:
	install -c -d $(FX_INSTALL_PATH)include/
	install -c -d $(FX_INSTALL_PATH)lib/
	install -c -p $(TARGETS) $(FX_INSTALL_PATH)lib/
	install -c -p *.h $(FX_INSTALL_PATH)include/

test: $(TARGETS)
	$(CC) -fPIC -g -o $(TEST) $(TEST).c $(INCLUDE_PATH) $(LIBRARY_PATH) -lHttpClientApi -lcurl -lssl -lrtmp -lcrypto -lrt -lidn -lz -lzip -ldl
	
clean:
	rm -f $(TARGETS) $(OBJECTS) $(TEST)
