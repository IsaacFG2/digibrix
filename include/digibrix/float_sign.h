#ifndef FLOAT_SIGN_H
#define FLOAT_SIGN_H
float sign(float x);
#endif
#ifdef FLOAT_SIGN_IMPLEMENTATION
#include <stdint.h>
#include <bit>
using namespace std;
float sign(float x) {
	uint32_t bits = bit_cast<uint32_t>(x);
	uint32_t notZero = bits & 0x7FFFFFFFu;
	uint32_t isNegative = bits & 0x80000000u;
	uint32_t mask = -(notZero && true);
	uint32_t result = (isNegative | 0x3F800000u) & mask;
	return bit_cast<float>(result);
}
#endif
