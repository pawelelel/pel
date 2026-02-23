//
// Created by pawel on 20.02.2026.
//

#include "integer.h"

struct Integer * createFromUnsigned(unsigned long long number)	 {
	struct Integer * integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}

	unsigned long long tmp = number;
	size_t size = 0;

	do {
		tmp >>= 8;
		size++;
	} while (tmp != 0);

	integer->digits = malloc(sizeof(unsigned char) * size);
	if (!integer->digits) {
		free(integer);
		return NULL;
	}

	integer->sign = 1;
	integer->length = size;

	for (size_t i = 0; i < size; ++i) {
		integer->digits[i] = (number & 0xff);
		number >>= 8;
	}

	return integer;
}

struct Integer * createFromSigned(signed long long number) {
	struct Integer * integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}

	integer->sign = number < 0 ? -1 : 1;

	unsigned long long absNumber = number < 0 ? -(unsigned long long) number : (unsigned long long) number;

	unsigned long long tmp = absNumber;
	size_t size = 0;

	do {
		tmp >>= 8;
		size++;
	} while (tmp != 0);

	integer->digits = malloc(sizeof(unsigned char) * size);
	if (!integer->digits) {
		free(integer);
		return NULL;
	}

	integer->length = size;

	for (size_t i = 0; i < size; ++i) {
		integer->digits[i] = (absNumber & 0xff);
		absNumber >>= 8;
	}

	return integer;
}

struct Integer * CreateIntegerFromChar(signed char number) {
	return createFromSigned(number);
}

struct Integer * CreateIntegerFromUnsignedChar(unsigned char number) {
	return createFromUnsigned(number);
}

struct Integer * CreateIntegerFromShort(signed short number) {
	return createFromSigned(number);
}

struct Integer * CreateIntegerFromUnsignedShort(unsigned short number) {
	return createFromUnsigned(number);
}

struct Integer * CreateIntegerFromInt(signed int number) {
	return createFromSigned(number);
}

struct Integer * CreateIntegerFromUnsignedInt(unsigned int number) {
	return createFromUnsigned(number);
}

struct Integer * CreateIntegerFromLong(signed long number) {
	return createFromSigned(number);
}

struct Integer * CreateIntegerFromUnsignedLong(unsigned long number) {
	return createFromUnsigned(number);
}

struct Integer * CreateIntegerFromLongLong(signed long long number) {
	return createFromSigned(number);
}

struct Integer * CreateIntegerFromUnsignedLongLong(unsigned long long number) {
	return createFromUnsigned(number);
}

void DestroyInteger(struct Integer *integer) {
	if (!integer) {
		return;
	}
	free(integer->digits);
	free(integer);
}

char * IntegerToString(struct Integer *integer, int base) {

}

/**
 * Calculates sum of absolute values of both integers
 *
 * @param left first integer
 * @param right second Integer
 * @return new Integer which is sum of absoulte values of both integers
 */
struct Integer * SumAbs(struct Integer* left, struct Integer* right) {

	struct Integer * integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}
	integer->sign = 1;
	integer->length = left->length > right->length ? left->length : right->length;
	integer->digits = malloc(sizeof(unsigned char) * (integer->length + 1));
	if (!integer->digits) {
		free(integer);
		return NULL;
	}

	unsigned char carry = 0;

	for (int i = 0; i < integer->length; ++i) {
		unsigned char l = left->digits[i];
		unsigned char r = right->digits[i];
		if (i >= left->length) {
			l = 0;
		}
		if (i >= right->length) {
			r = 0;
		}

		unsigned short sum = l + r + carry;
		integer->digits[i] = sum;
		sum >>= 8;
		carry = sum;
	}
	if (carry != 0) {
		integer->digits[integer->length] = carry;
	}
	else {
		void* ptr = realloc(integer->digits, integer->length);
		if (ptr == NULL) {
			free(integer->digits);
			free(integer);
			return NULL;
		}
		integer->digits = ptr;
	}


	return integer;
}

struct Integer * Sum(struct Integer *left, struct Integer *right) {
	if (!left || !right) {
		return NULL;
	}

	return SumAbs(left, right);
}

struct Integer * Subtract(struct Integer *left, struct Integer *right) {
}

struct Integer * Multiply(struct Integer *left, struct Integer *right) {
}

struct Integer * Power(struct Integer *left, struct Integer *right) {
}

struct Integer * Negate(struct Integer *integer) {
	integer->sign = integer->sign > 0 ? -1 : 1;
	return integer;
}

struct Integer * Modulo(struct Integer *left, struct Integer *right) {
}

struct Integer * Remainder(struct Integer *left, struct Integer *right) {
}

struct Integer * Absolute(struct Integer *integer) {
	if (integer->sign == -1) {
		integer->sign = 1;
	}
	return integer;
}

/**
 * Compares 2 Integers
 *
 * @param left first element
 * @param right second element
 * @return <br>
 * (-1) left < right<br>
 * (0) left = right<br>
 * (1) left > right<br>
 */
int Compare(struct Integer *left, struct Integer *right)
{
	if (!left || !right) {
		return 0;
	}

	if (left->sign != right->sign) {
		return left->sign > right->sign ? 1 : -1;
	}

	char sign = left->sign;

	if (left->length != right->length)
		return left->length > right->length ? sign : -sign;

	for (unsigned long long i = left->length; i-- > 0;) {
		if (left->digits[i] != right->digits[i]) {
			return left->digits[i] > right->digits[i] ? sign : -sign;
		}
	}

	return 0;
}