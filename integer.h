//
// Created by pawel on 20.02.2026.
//

#ifndef PCL_INTEGER_H
#define PCL_INTEGER_H

#include <windows.h>

struct Integer {
	char sign;
	unsigned char* digits;
	unsigned long long length;
};

struct Integer* CreateIntegerFromChar(signed char number);
struct Integer* CreateIntegerFromUnsignedChar(unsigned char number);

struct Integer* CreateIntegerFromShort(signed short number);
struct Integer* CreateIntegerFromUnsignedShort(unsigned short number);

struct Integer* CreateIntegerFromInt(signed int number);
struct Integer* CreateIntegerFromUnsignedInt(unsigned int number);

struct Integer* CreateIntegerFromLong(signed long number);
struct Integer* CreateIntegerFromUnsignedLong(unsigned long number);

struct Integer* CreateIntegerFromLongLong(signed long long number);
struct Integer* CreateIntegerFromUnsignedLongLong(unsigned long long number);

void DestroyInteger(struct Integer* integer);

char* IntegerToString(struct Integer* integer, int base);

struct Integer* Sum(struct Integer* left, struct Integer* right);

struct Integer* Subtract(struct Integer* left, struct Integer* right);

struct Integer* Multiply(struct Integer* left, struct Integer* right);

struct Integer* Power(struct Integer* left, struct Integer* right);

struct Integer* Negate(struct Integer* integer);

struct Integer* Modulo(struct Integer* left, struct Integer* right);

struct Integer* Divide(struct Integer* left, struct Integer* right);

struct Integer* Absolute(struct Integer* integer);

int Compare(struct Integer* left, struct Integer* right);

BOOL IsZero(struct Integer* integer);

struct Integer * CreateZeroInteger(void);

struct Integer * CreateOneInteger(void);

struct Integer * CreateMinusOneInteger(void);

void Normalize(struct Integer* integer);

struct Integer* Clone(struct Integer* integer);

struct Integer * FromString(struct Integer* integer, char* string);

#endif //PCL_INTEGER_H