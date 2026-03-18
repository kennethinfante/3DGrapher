#ifndef EVALUATE_H
#define EVALUATE_H

extern "C"
{
	#include <stdio.h>
}

#include "EVALD.h"
#include "uString.h"

class Evaluate
{
public:
	static float Eval(uString& equation, const float& x, const float& y, int* epos);
};

#endif
