#ifndef FTOA_H
#define FTOA_H

// ftoa - Float To ASCII conversion.
// gint's sprintf doesn't support %f on SH4 (causes TLB miss crash),
// so we convert floats to strings manually.
// Output format: [-]digits.digit (1 decimal place, e.g. "3.1", "-0.5")
static inline void ftoa(char *buf, float val)
{
	char *p = buf;
	if (val < 0) { *p++ = '-'; val = -val; }
	int integer = (int)val;
	int frac = (int)((val - integer) * 10.0f + 0.5f);
	if (frac >= 10) { integer++; frac = 0; }
	// Write integer part
	if (integer == 0) {
		*p++ = '0';
	} else {
		char tmp[10];
		int n = 0;
		while (integer > 0) { tmp[n++] = '0' + (integer % 10); integer /= 10; }
		for (int i = n - 1; i >= 0; i--) *p++ = tmp[i];
	}
	*p++ = '.';
	*p++ = '0' + frac;
	*p = '\0';
}

#endif
