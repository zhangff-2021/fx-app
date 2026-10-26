#
# Makefile for FX project version 0.1.0
# 
# created by Yang Cheng<yangc0321@emicnet.com>
#

CC=gcc 


OBJECTS = test_phone_number_type.o
TARGETS = test_phone_number_type

all : $(TARGETS)
       
test_phone_number_type : $(OBJECTS)
	$(CC) -o test_phone_number_type $(OBJECTS)
	
.c.o:
	$(CC) -c -Werror  $< -o $@

install:

clean : 
	rm -f $(TARGETS) $(OBJECTS)
