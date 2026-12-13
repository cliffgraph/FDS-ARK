#pragma once
#include <stdio.h>

#ifdef FOR_DEBUG_PRINT
	#define DML(...) printf(__VA_ARGS__)
#else
	#define DML(...)
#endif