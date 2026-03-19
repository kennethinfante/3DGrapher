# Full fxsdk Port Plan for 3DGrapherKen

## Current Status

The code compiles and links with fxsdk 2.11/gint, but crashes with TLB miss
errors on the fx-9750GIII when graphing. The root cause is that the Matrix/Vector
classes perform hundreds of tiny heap allocations that exhaust or fragment the
calculator's ~30-40KB of usable heap.

---

## TIER 1: CRITICAL -- Stability (Fix the crashes)

These changes directly address the TLB miss crashes. They are deeply intertwined
and should be done together.

### 1.1 Replace Matrix with fixed-size Mat4 struct

**Problem:** `Matrix` stores data as `float **m`, doing `new float*[rows]` +
`new float[cols]` per row in `SetSpace()`. A 4x4 matrix = 5 heap allocations.
A 4x1 vector = 5 heap allocations. Each allocation has 8-16 bytes of malloc
overhead, so a Vector that needs 16 bytes of data actually uses ~100 bytes.

**Solution:** Replace with two plain structs (no inheritance, no heap):

```c
struct Mat4 { float d[16]; };   // 64 bytes, inline
struct Vec4 { float x,y,z,w; }; // 16 bytes, inline
```

Provide free functions: `mat4_mul_mat4()`, `mat4_mul_vec4()`, `mat4_inverse()`,
`mat4_identity()`, etc.

**Impact:** Eliminates ~95% of all heap allocations.

### 1.2 Replace Vector class

**Problem:** `Vector` inherits from `Matrix` -- every vertex is a Vector, so
200 Vectors (100 vertices + 100 pixels) = 1000 heap allocations just for storage.

**Solution:** Replace with `Vec4` from 1.1. Migrate all callers:
- `vec(0)` -> `vec.x`
- `vec(1)` -> `vec.y`
- `vec(2)` -> `vec.z`
- `vec(3)` -> `vec.w`

### 1.3 Fix Object class

**Problem:** `Object` has two `Matrix` members (TransMat, InverseMat) = 10 heap
allocations at construction. `RotateGlobal()` creates 3 temporary 4x4 matrices
on each call = 30 more heap allocations per rotation, all freed immediately.

**Solution:** Replace with `Mat4` members. Rotation matrices become stack-local
`Mat4` values with zero heap involvement.

### 1.4 Fix View::Project3Dto2D (the hot path)

**Problem:** Called for every vertex every frame. Creates ~25-30 temporary
heap-allocated Matrix/Vector objects per call. With 100 vertices = 2500-3000
malloc+free per frame.

**Solution:** With `Mat4`/`Vec4` as value types, this becomes trivial stack math.

### 1.5 Fix Mesh to use Vec4 arrays

**Problem:** `new Vector[100]` triggers 500 sub-allocations (5 per Vector).

**Solution:** `new Vec4[100]` = single 1600-byte allocation, zero sub-allocations.

**Memory comparison (10x10 grid, 1 function):**

| Component          | Old (estimated) | New (estimated) |
|--------------------|-----------------|-----------------|
| 100 Vertices       | ~10,000 bytes   | 1,600 bytes     |
| 100 Pixels         | ~10,000 bytes   | 1,600 bytes     |
| Indices (162 ints) | 648 bytes       | 648 bytes       |
| Object transforms  | ~1,000 bytes    | 128 bytes       |
| **Per function**   | **~22,000**     | **~4,076**      |
| 6 functions max    | Would not fit   | ~24,456 bytes   |

### 1.6 Remove CommonUtil CPU overclocking

**Problem:** Directly writes to hardware registers (CPG, WDT). On gint this is
either a no-op or dangerous -- gint manages the clock itself.

**Solution:** Remove CommonUtil.h/.cpp entirely. Remove the calls in Grapher.cpp.
If overclock is desired, use gint's clock APIs.

### 1.7 Move EVALD.h ErrMsgs into EVALD.c

**Problem:** `static const char *ErrMsgs[]` in the header creates a copy in
every translation unit that includes it.

**Solution:** Move definition to EVALD.c. Declare `extern` in header, or remove
from header entirely (it's only used in EVALD.c).

---

## TIER 2: IMPORTANT -- Performance

### 2.1 Pre-compute view-projection matrix

**Problem:** `Project3Dto2D` does two matrix-vector multiplies per vertex
(inverse view * vertex, then ortho * result). The inverse and ortho matrices
don't change between vertices.

**Solution:** Compute `Mat4 viewProj = orthoMat * inverseMat` once when the
camera moves. Per-vertex work becomes a single mat4*vec4 multiply.

### 2.2 Skip projection when camera hasn't moved

**Problem:** All vertices are re-projected every frame even when the camera
is stationary. Since `getkey()` blocks, each keypress triggers a full re-project.

**Solution:** Add a `projectionDirty` flag. Only re-project when the camera
transform has actually changed.

### 2.3 Optimize 4x4 matrix inverse

**Problem:** The general `Inverse()` -> `Adj()` -> 16 sub-matrices with
determinants is expensive and allocates heavily.

**Solution:** Write a dedicated `mat4_inverse()` using the direct cofactor
expansion (~50 lines, no allocations). For rigid-body transforms (rotation +
translation), the inverse is even cheaper: transpose the 3x3 part, negate the
translation.

### 2.4 Replace uString with fixed char buffers

**Problem:** `uString` heap-allocates for every string. Used for button labels
(4-5 chars), equation storage, display formatting.

**Solution:**
- Button labels: `char title[8]`
- Function equations: `char equation[64]`
- Error messages: already take `const char*`, no wrapper needed
- Keep uString only for EditTextState where dynamic text editing is needed

### 2.5 Optimize Evaluate::Eval

**Problem:** `sprintf(s, "(0*((X=(x=%f))+(Y=(y=%f))))+%s", x, y, equation)`
is called for every grid point (100 times). It re-parses the equation with
variable assignments embedded.

**Solution:** Use EVALD's `SetValue()` or `Consts[]` table to set x/y directly,
then evaluate just the equation string. Eliminates 100 sprintf + reparse calls.

---

## TIER 3: NICE-TO-HAVE -- Code Quality

### 3.1 Remove all _MSC_VER conditionals

All `#if _MSC_VER == 1200` / `#if _MSC_VER != 1200` blocks can be removed.
Keep only the gint code path. If SDL desktop testing is desired later, use
`#ifdef TARGET_FX9860G` / `#ifdef TARGET_SDL`.

### 3.2 Remove #include <iostream>

Several files include `<iostream>` (GameStatus.h unconditionally). This header
is unavailable/heavy on freestanding targets. Replace debug output with
`dtext()` or remove entirely.

### 3.3 Eliminate virtual functions (optional)

`GameStatus` uses pure virtual `Input()`/`Proccess()`/`Display()`. With only
3-4 concrete states, this could be a switch/enum. Removes the need for
`-fno-rtti` and the vtable pointer overhead. Low priority since the overhead
is small compared to allocation issues.

### 3.4 Move PROTOSD.H function bodies to a .c file

`PROTOSD.H` defines function bodies (Lcm, Gcd, IIF, etc.) directly in the
header. Move to a .c file, keep only declarations in the header.

### 3.5 Use gint timer API for frame pacing (optional)

Currently the app blocks on `getkey()` so frames are input-driven. If
continuous animation (auto-rotate) is desired, use `pollevent()` + gint timers.

---

## Recommended Implementation Order

1. **Phase 1:** Items 1.1-1.5 together (Mat4/Vec4 rewrite). This is the biggest
   change but solves the crash. Touch Matrix, Vector, Object, Mesh, View,
   Grapher, Function, GrapherOverlay, Point simultaneously.

2. **Phase 2:** Items 1.6, 1.7, 3.1, 3.2 (cleanup). Mechanical removals.

3. **Phase 3:** Items 2.1-2.5 (performance). Optimize hot paths.

4. **Phase 4:** Tier 3 items as time permits.

---

## Notes

- The fx-9750GIII has ~60KB total RAM, with ~30-40KB usable heap after gint
- The old Casio SDK apparently had a more compact malloc, which is why this
  code worked on the original fx-9860G despite the heavy allocation pattern
- gint's malloc has standard bookkeeping overhead per allocation (~8-16 bytes)
- After the Mat4/Vec4 rewrite (Phase 1), heap usage drops from "doesn't fit"
  to ~25KB for 6 functions, leaving room for the rest of the app
