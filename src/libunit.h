#ifndef LIBUNIT_H
#define LIBUNIT_H

#include <stdio.h>
#include <stdint.h>

static uint16_t lu_failed	= 0;

static uint16_t lu_tests_failed = 0;
static uint16_t lu_tests_total	= 0;

#define LU_FACT(condition) \
	do { \
		if(!(condition)) { \
			fprintf(stderr, "%s:%d: ! FAIL: %s\n", __FILE__, __LINE__, #condition); \
			++lu_failed; \
		} \
	} while(0)

#define LU_TEST(name) static void name(void)

#define LU_RUN(test) \
	do { \
		uint16_t lu_before = lu_failed; \
		test(); \
		++lu_tests_total; \
		if(lu_before != lu_failed) { \
			++lu_tests_failed; \
			fprintf(stderr, "  ^ in test: %s\n", #test); \
		} \
	} while(0)

static inline int lu_report(void) {
	fprintf(stderr, "%d/%d tests passed.\n", (lu_tests_total - lu_tests_failed), lu_tests_total);
	return (lu_tests_failed != 0);
}

#endif

