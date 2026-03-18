#ifndef CLIP_H
#define CLIP_H

// Cohen-Sutherland line clipping.
// Clips line (x1,y1)-(x2,y2) to the rectangle (0,0)-(w-1,h-1).
// Returns true if the line is visible (and modifies the coordinates).
// Returns false if the line is fully outside.
static inline bool clip_line(int &x1, int &y1, int &x2, int &y2, int w, int h)
{
	const int xmin = 0, ymin = 0;
	const int xmax = w - 1, ymax = h - 1;

	#define CL_OUTCODE(x, y) \
		(((x) < xmin ? 1 : 0) | ((x) > xmax ? 2 : 0) | \
		 ((y) < ymin ? 4 : 0) | ((y) > ymax ? 8 : 0))

	int oc1 = CL_OUTCODE(x1, y1);
	int oc2 = CL_OUTCODE(x2, y2);

	for (;;)
	{
		if ((oc1 | oc2) == 0)
			return true;  // both inside
		if (oc1 & oc2)
			return false; // both outside same side

		int oc = oc1 ? oc1 : oc2;
		int x, y;
		int dx = x2 - x1, dy = y2 - y1;

		if (oc & 8)      { if (dy == 0) return false; x = x1 + dx * (ymax - y1) / dy; y = ymax; }
		else if (oc & 4) { if (dy == 0) return false; x = x1 + dx * (ymin - y1) / dy; y = ymin; }
		else if (oc & 2) { if (dx == 0) return false; y = y1 + dy * (xmax - x1) / dx; x = xmax; }
		else             { if (dx == 0) return false; y = y1 + dy * (xmin - x1) / dx; x = xmin; }

		if (oc == oc1) { x1 = x; y1 = y; oc1 = CL_OUTCODE(x1, y1); }
		else           { x2 = x; y2 = y; oc2 = CL_OUTCODE(x2, y2); }
	}

	#undef CL_OUTCODE
}

#endif
