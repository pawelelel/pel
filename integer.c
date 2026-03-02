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
	// TODO implement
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

	for (unsigned long long i = 0; i < integer->length; ++i) {
		unsigned char l = (i < left->length) ? left->digits[i] : 0;
		unsigned char r = (i < right->length) ? right->digits[i] : 0;

		unsigned short sum = l + r + carry;
		integer->digits[i] = sum;
		sum >>= 8;
		carry = sum;
	}

	if (carry != 0) {
		integer->digits[integer->length] = carry;
		integer->length++;
	}
	else {
		void* ptr = realloc(integer->digits, sizeof(unsigned char) * integer->length);
		if (ptr == NULL) {
			free(integer->digits);
			free(integer);
			return NULL;
		}
		integer->digits = ptr;
	}

	Normalize(integer);
	return integer;
}

/**
 * Just a left - right without sign
 *
 * @param left first integer
 * @param right second Integer
 * @return new Integer which equals left - right
 */
struct Integer * SubAbs(struct Integer* left, struct Integer* right) {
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

	unsigned char borrow = 0;

	for (unsigned long long i = 0; i < integer->length; ++i) {
		unsigned char l = (i < left->length) ? left->digits[i] : 0;
		unsigned char r = (i < right->length) ? right->digits[i] : 0;
		unsigned short sub;

		if (l < r + borrow) {
			sub = (unsigned short)l + 256 - r - borrow;
			borrow = 1;
		} else {
			sub = (unsigned short)l - r - borrow;
			borrow = 0;
		}

		integer->digits[i] = sub & 0xFF;
	}

	if (borrow != 0) {
		// error left < right
		free(integer->digits);
		free(integer);
		return NULL;
	}

	Normalize(integer);
	return integer;
}

/**
 * Sums two Integers
 *
 * @param left first integer
 * @param right second Integer
 * @return new Integer which equals left + right
 */
struct Integer * Sum(struct Integer *left, struct Integer *right) {
	if (!left || !right) {
		return NULL;
	}

	if (left->sign == right->sign) {
		struct Integer * result = SumAbs(left, right);
		if (!result) {
			return NULL;
		}
		result->sign = left->sign;
		return result;
	}

	signed char leftSign = left->sign;
	signed char rightSign = right->sign;
	left->sign = right->sign = 1;
	int cmp = Compare(left, right);
	left->sign = leftSign;
	right->sign = rightSign;
	if (cmp == 0) {
		struct Integer* result = malloc(sizeof(struct Integer));
		result->sign = 1;
		result->length = 1;
		result->digits = malloc(1);
		result->digits[0] = 0;
		return result;
	}

	if (cmp > 0) {
		struct Integer* result = SubAbs(left, right);
		if (!result) {
			return NULL;
		}
		result->sign = leftSign;
		return result;
	}

	struct Integer* result = SubAbs(right, left);
	if (!result) {
		return NULL;
	}
	result->sign = rightSign;
	return result;
}

/**
 * Substracts two Integers
 *
 * @param left first integer
 * @param right second Integer
 * @return new Integer which equals left - right
 */
struct Integer* Subtract(struct Integer* left, struct Integer* right)
{
	if (!left || !right) {
		return NULL;
	}

	if (left->sign != right->sign) {
		struct Integer* result = SumAbs(left, right);
		if (!result) {
			return NULL;
		}

		result->sign = left->sign;
		return result;
	}

	signed char leftSign = left->sign;
	signed char rightSign = right->sign;
	left->sign = right->sign = 1;
	int cmp = Compare(left, right);
	left->sign = leftSign;
	right->sign = rightSign;

	if (cmp == 0) {
		return CreateZeroInteger();
	}

	struct Integer* result;

	if (cmp > 0) {
		result = SubAbs(left, right);
		result->sign = left->sign;
	} else {
		result = SubAbs(right, left);
		result->sign = -left->sign;
	}

	return result;
}

struct Integer * Multiply(struct Integer *left, struct Integer *right) {
	if (!left || !right) {
		return NULL;
	}

	if (IsZero(left) || IsZero(right)) {
		return CreateZeroInteger();
	}

	struct Integer * result = malloc(sizeof(struct Integer));
	if (!result) {
		return NULL;
	}
	unsigned long long resultLength = left->length + right->length;
	result->length = resultLength;
	result->digits = malloc(sizeof(unsigned char) * resultLength);
	if (!result->digits) {
		free(result);
		return NULL;
	}
	memset(result->digits, 0, resultLength * sizeof(unsigned char));

	result->sign = left->sign * right->sign;

	unsigned int carry = 0;
	for (unsigned long long i = 0; i < left->length; ++i) {
		carry = 0;
		for (unsigned long long j = 0; j < right->length; ++j) {
			unsigned short mul = result->digits[i+j] + left->digits[i] * right->digits[j] + carry;

			result->digits[i+j] = mul & 0xFF;
			carry = mul >> 8;
		}

		unsigned int sum = result->digits[i + right->length] + carry;

		result->digits[i + right->length] = sum & 0xFF;

		unsigned int carry2 = sum >> 8;
		unsigned long long k = i + right->length + 1;

		while (carry2 && k < result->length) {
			unsigned int s = result->digits[k] + carry2;
			result->digits[k] = s & 0xFF;
			carry2 = s >> 8;
			k++;
		}
	}

	Normalize(result);

	return result;
}

struct Integer * Power(struct Integer *left, struct Integer *right) {
	// TODO implement
}

struct Integer * Negate(struct Integer *integer) {
	if (IsZero(integer)) {
		return integer;
	}

	integer->sign = integer->sign > 0 ? -1 : 1;
	return integer;
}

struct Integer * Modulo(struct Integer *left, struct Integer *right) {
	// TODO implement
}

struct Integer * Divide(struct Integer *left, struct Integer *right) {
	// TODO implement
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

BOOL IsZero(struct Integer *integer) {
	if (!integer) {
		return FALSE;
	}
	return integer->length == 1 && integer->digits[0] == 0;
}

struct Integer * CreateZeroInteger(void) {
	struct Integer* integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}
	integer->sign = 1;
	integer->length = 1;
	integer->digits = malloc(1);
	if (!integer->digits) {
		free(integer);
		return NULL;
	}
	integer->digits[0] = 0;
	return integer;
}

struct Integer * CreateOneInteger(void) {
	struct Integer* integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}
	integer->sign = 1;
	integer->length = 1;
	integer->digits = malloc(1);
	if (!integer->digits) {
		free(integer);
		return NULL;
	}
	integer->digits[0] = 1;
	return integer;
}

struct Integer * CreateMinusOneInteger(void) {
	struct Integer* integer = malloc(sizeof(struct Integer));
	if (!integer) {
		return NULL;
	}
	integer->sign = -1;
	integer->length = 1;
	integer->digits = malloc(1);
	if (!integer->digits) {
		free(integer);
		return NULL;
	}
	integer->digits[0] = 1;
	return integer;
}

void Normalize(struct Integer *integer) {
	if (!integer) {
		return;
	}

	while (integer->length > 1 && integer->digits[integer->length - 1] == 0) {
		integer->length--;
	}

	void* ptr = realloc(integer->digits, sizeof(unsigned char) * integer->length);
	if (ptr == NULL) {
		return;
	}
	integer->digits = ptr;
}

struct Integer * FromString(struct Integer *integer, char *string) {
	// TODO implement
}

struct Integer * Clone(struct Integer *integer) {
	struct Integer* clone = malloc(sizeof(struct Integer));
	if (!clone) {
		return NULL;
	}

	clone->sign = integer->sign;
	clone->length = integer->length;
	clone->digits = malloc(clone->length * sizeof(unsigned char));
	if (!clone->digits) {
		free(clone);
		return NULL;
	}
	memcpy(clone->digits, integer->digits, clone->length * sizeof(unsigned char));
	return clone;
}
