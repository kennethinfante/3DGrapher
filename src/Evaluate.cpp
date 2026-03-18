#include "Evaluate.h"

float Evaluate::Eval(uString& equation, const float& x, const float& y, int* epos)
{
	// Set x/y values directly in EVALD's constants table.
	// This avoids sprintf with %f which crashes on gint/SH4.
	SetXY((double)x, (double)y);

	double result;

	(void)!EvaluateD((char*)equation.GetText(), &result, epos);

	return float(result);
}
