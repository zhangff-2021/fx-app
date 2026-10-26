#!/bin/sh
while read line
do
	echo "line: " $line
	./test_phone_number_type "$line"
	echo ""
done < phone_numbers
