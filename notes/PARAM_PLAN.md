# 3D Parametric Equations Support

## Overview

Add support for 3D parametric curves where X, Y, Z are each defined as
functions of a parameter t:

```
X(t) = Cos(t)
Y(t) = Sin(t)
Z(t) = t
```

This traces a 3D curve (e.g., helix, Lissajous, spiral) rather than a surface.

## Changes Required

### 1. EVALD — Add t variable (Easy)

Add `t` to the constants table in EVALD.c alongside x/y. Create a `SetT()`
function similar to `SetXY()`. The evaluator already supports arbitrary
variable names so this is minimal work.

### 2. Menu — Parametric input mode (Medium)

Currently the menu has 6 slots: Z1...Z6, each a single equation.

For parametric mode, each curve needs 3 equations (Xt, Yt, Zt). Options:

- **Option A:** Separate mode toggle (F-key) that switches the menu between
  "Surface" mode (current Z1-Z6) and "Parametric" mode (showing Xt1=, Yt1=,
  Zt1= grouped). Can support 2 parametric curves in 6 slots.

- **Option B:** Use Z1/Z2/Z3 as Xt/Yt/Zt when parametric is enabled. Simpler
  but limits to 2 parametric curves max.

Recommendation: Option A with an F-key toggle.

### 3. Function/Mesh — Parametric evaluation (Medium)

Current flow:
- 2D grid of (x, y) values
- Evaluate Z = f(x, y) at each grid point
- Build triangle mesh from the grid

Parametric flow:
- 1D array of t values from tMin to tMax with tStep
- Evaluate X(t), Y(t), Z(t) at each t
- Store as a polyline (array of Vec4 points), not a triangle mesh

Need either:
- A new `ParametricFunction` class alongside `Function`
- Or extend `Function` with a mode flag and separate evaluation path

The Mesh class currently stores vertices + triangle indices. For parametric
curves, we only need vertices (connected sequentially as a line strip) with
no triangle indices.

### 4. VWindow — t-range settings (Easy)

Add to the Settings struct:
- `float tMin` (default: 0)
- `float tMax` (default: 6.28 = 2*Pi)
- `float tStep` (default: 0.1)

Show these in the VWindow settings screen when parametric mode is active.
Hide x/y range settings (or keep them for viewport bounds).

### 5. Rendering — Line strip drawing (Easy)

Parametric curves are drawn as connected line segments, not filled triangles.

```
for (int i = 0; i < numPoints - 1; i++) {
    Point A = projected[i];
    Point B = projected[i + 1];
    gRenderer->DrawLine(A.x, A.y, B.x, B.y, true);
}
```

Use the existing `clip_line()` for screen clipping. No triangle/normal/
backface logic needed.

### 6. Trace — Follow parameter t (Easy)

In trace mode for parametric curves, the arrow keys should step through t
values (left/right = decrease/increase t) instead of moving in x/y.

Display: `t=0.5 x=0.9 y=0.5 z=0.5`

## Example Equations to Test

| Name | X(t) | Y(t) | Z(t) | t range |
|------|-------|-------|-------|---------|
| Helix | Cos(t) | Sin(t) | t/5 | 0 to 20 |
| Trefoil knot | Sin(t)+2*Sin(2*t) | Cos(t)-2*Cos(2*t) | -Sin(3*t) | 0 to 6.28 |
| Lissajous 3D | Sin(2*t) | Sin(3*t) | Sin(5*t) | 0 to 6.28 |
| Spiral | t*Cos(t)/5 | t*Sin(t)/5 | t/5 | 0 to 20 |
| Circle | Cos(t) | Sin(t) | 0 | 0 to 6.28 |

## Implementation Order

1. Add t variable to EVALD (5 min)
2. Add t-range settings to VWindow (30 min)
3. Create parametric evaluation + line-strip storage in Function/Mesh (2-3 hrs)
4. Add line-strip rendering path in Grapher::Display (30 min)
5. Add parametric mode toggle in Menu (1-2 hrs)
6. Update trace for parametric (30 min)

## Memory Estimate

A parametric curve with 200 points:
- 200 Vec4 vertices = 3,200 bytes
- 200 Vec4 pixels = 3,200 bytes
- No indices needed
- Total: ~6.4KB per curve

Can fit 3-4 parametric curves in the available ~30KB heap alongside the
existing surface graph infrastructure.
