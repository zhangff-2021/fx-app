#include <stdio.h>
#include <stdlib.h>
#include "../include/PhoneNumberType.h"


int main(int argc, char **argv)
{
	char *number;
	int type;
	char truncated_number[64];

	if(argc < 2)
	{
		printf("Usage: test_phone_number_type <number>\n");
		exit(1);
	}

	number = argv[1];
	printf("Input phone number: %s\n", number);

	type = PhoneNumberType(number, truncated_number);
	printf("Phone number type: %d, truncated_number: %s\n", type, truncated_number);
	return 0;
}
