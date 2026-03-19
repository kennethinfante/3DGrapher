# 3DGrapherKen Source Code Guide

## Application Overview

This is a 3D function grapher for the Casio fx-9750GIII and fx-CG50.
The user enters equations like `X^2+Y^2` for Z, and the app renders a 3D
surface that can be rotated, zoomed, and traced.

**Dual target build:**
- `fxsdk build-fx` → `3DGraphKen.g1a` (fx-9750GIII, 128x64, monochrome)
- `fxsdk build-cg` → `3DGraphKen.g3a` (fx-CG50, 396x224, color)

Platform-specific code is behind `#ifdef FXCG50` / `#else` guards.

The app has three screens:
- **Main Menu** — Enter up to 6 equations (Z1-Z6)
- **View Window** — Configure axis ranges, grid resolution, camera angles
- **3D Grapher** — Renders and interacts with the 3D graph

## App Flow

```
Main Menu ──[F6 Draw]──► 3D Grapher
    │                        │
    │ [F3 VWin]              │ [EXIT]
    ▼                        ▼
View Window ──[EXIT]──► Main Menu
```

## Platform Differences

| Feature | fx-9750GIII | fx-CG50 |
|---------|-------------|---------|
| Screen | 128x64 mono | 396x224 color |
| Grid default | 10x10 | 15x15 |
| Rendering | Wireframe, no sorting | Solid colored faces, Z-sorted |
| Function colors | N/A (text labels instead) | Blue, Red, Green, Orange, Purple, Teal |
| SolidMesh default | Off | On |
| Initial zoom | 1x | 1.3x zoom-out |
| Key repeat | None (blocking getkey) | Fast repeat when held (150ms/50ms) |
| Button size | 20x7 | 64x14 |

## Source Files

### Core Application

**Main.cpp**
Entry point. Creates a heap-allocated `Game` object with platform-appropriate
screen size (128x64 on fx, 396x224 on CG50) and runs the main loop:
UpdateCurrentState → RunCurrentState (Process → Display → Input) → repeat.

**Game.h / Game.cpp**
The top-level controller. Owns all major objects: Renderer, VWindow, Grapher,
Menu, EditTextState. Handles state transitions between screens (Menu → Grapher,
Menu → VWindow, etc.) via `UpdateCurrentState()`.

**GameStatus.h / GameStatus.cpp**
Abstract base class for all screens. Defines the interface: `Input()`,
`Proccess()`, `Display()` (pure virtual). Each screen inherits from this.
Also holds the `state` and `nextState` enums for screen transitions.

### 3D Math

**math3d.h / math3d.cpp**
Defines two plain structs with zero heap allocation:
- `Vec4` — 4-component vector (x, y, z, w). 16 bytes, inline. Used for 3D
  vertices, pixel positions, and any point in space. Has `operator()(int)` for
  backward compatibility with old `vec(0)` syntax.
- `Mat4` — 4x4 matrix. 64 bytes, inline (`float d[16]`, row-major). Used for
  transformation matrices (rotation, scale, translation, projection).
- Free functions: `mat4_identity()`, `mat4_zero()`, `mat4_mul()`,
  `mat4_mul_vec4()`, `mat4_inverse()` (direct cofactor expansion, no heap).
- Operator overloads: `Mat4 * Mat4`, `Mat4 * Vec4` for natural syntax.

**Object.h / Object.cpp**
Base class for anything with a position/orientation in 3D space. Contains:
- `TransMat` (Mat4) — the cumulative transformation matrix
- `InverseMat` (Mat4) — cached inverse, recomputed only when `needUpdate` is true
- Methods: `RotateGlobal()`, `ScaleGlobal()`, `TranslationGlobal()`,
  `TranslationLocal()`, `ResetMatrix()`
- `GetInverse()` lazily computes and caches the inverse

**Mesh.h / Mesh.cpp**
Inherits from Object. Stores the actual 3D geometry:
- `Vec4* vertices` — array of 3D vertex positions (heap-allocated as one block)
- `Vec4* pixels` — array of projected 2D screen positions (same size)
- `int* indicesArray` — triangle indices (every 3 indices = one triangle face)
- `vertexCount`, `indicesCount` — sizes

**View.h / View.cpp**
Inherits from Object. Represents the camera. Contains:
- `OrthMat` (Mat4) — orthographic projection matrix
- `viewProjMat` (Mat4) — cached combined view-projection matrix
- `viewProjDirty` — dirty flag, only recomputes when camera moves
- `rotHist` (Vec4) — cumulative rotation history (for UI display)
- `Project3Dto2D(Vec4)` — the hot path. Uses cached viewProjMat to transform
  3D vertex to 2D screen coordinates in a single matrix-vector multiply.
- `DrawLine3D()` — projects and draws a 3D line
- `ViewBoundaries()` — sets the orthographic projection parameters
- `Zoom()` — scales the view boundaries
- `DrawAxisGizmo()` — draws X/Y/Z axis indicator in the upper-right corner.
  Larger on CG50 (20px axes, 30px from edge) vs fx (10px axes, 14px from edge).
- `GetScreenToWorldXY()` — returns normalized world XY directions for
  screen-right and screen-up. Used by trace mode so arrow keys move the cursor
  in screen-space directions regardless of camera rotation or zoom.

**clip.h**
Cohen-Sutherland line clipping algorithm. `clip_line()` clips a line segment
to screen bounds before drawing, preventing artifacts from extreme projected
coordinates.

### Equation Evaluation

**Evaluate.h / Evaluate.cpp**
Thin C++ wrapper around the C-based EVALD evaluator. `Eval(equation, x, y)`
sets x/y values directly in EVALD's constants table via `SetXY()`, then calls
`EvaluateD()` on the equation string. Returns error code for display.

**EVALD.h / EVALD.c**
Third-party recursive descent expression parser (C. Bond, 1995/1999). Evaluates
mathematical expressions as strings. Key parts:
- `Consts[]` — predefined constants (Pi, e, x, y, X, Y, physics constants)
- `Funcs[]` — recognized functions (Sin, Cos, Tan, Asin, Acos, Atan, Exp, Ln,
  Sqrt, Log10, Abs, Floor, Ceil, Min, Max, etc.)
- `Vars[]` — user-defined variables (set via `=` in expressions)
- `EvaluateD()` — entry point. Tokenizes and recursively parses the expression
  through Level1-Level6 (assignment → addition → multiplication → power →
  unary → literals/functions)
- `SetXY()` — sets x/y/X/Y values in the Consts table (avoids sprintf issues)
- Custom `my_strtod`/`my_atof`/`my_isalnum` replacements to avoid newlib's
  ctype lookup table which is not initialized in gint's freestanding environment

**PROTOSD.H**
Prototypes and definitions for auxiliary math functions used by EVALD:
Lcm, Gcd, IIF (inline if). The "D" stands for double-precision.

**auxconst.h / auxfuncs.h / auxcaps.h**
Additional constants, functions, and capabilities for EVALD's tables.

### Function and Grid

**Function.h / Function.cpp**
Represents one equation (e.g., Z1 = X^2+Y^2). Contains:
- `uString equation` — the equation text
- `Mesh object` — the 3D mesh generated from the equation
- `Xgrid`, `Ygrid` — grid resolution
- `lowerBoundary`, `UpperBoundary` (Vec4) — the x/y range used
- `SetGridRes(x, y)` — allocates the mesh for x*y vertices
- `UpdateGrid(min, max)` — evaluates the equation at each grid point, fills
  vertex positions, and builds triangle indices
- `CalculateSpaceRequired()` — estimates memory needed for the mesh

### Rendering

**Renderer.h / Renderer.cpp**
Thin wrapper around gint's display functions:
- `DrawLine()` → `dline()` with boolean black/white
- `DrawLineColor()` → `dline()` with int color (used on CG50)
- `PrintTextMini()` → `dtext()` with small font
- `PrintTextXY()` → `dtext()` with normal font
- `DrawBox()` → `drect()`
- `ClearScreen()` → `dclear(C_WHITE)`
- `UpdateScreen()` → `dupdate()`
- `SCREEN_WIDTH` / `SCREEN_HEIGHT` — set by Game at construction

**Triangle.h / Triangle.cpp**
Represents a triangle face for rendering:
- `DrawEdges()` / `DrawEdgesColor()` — draws wireframe edges (mono / color)
- `DrawSurface()` / `DrawSurfaceColor()` — fills the triangle via scanline
  rasterization (mono / color)
- `GetNormal()` — computes face normal for back-face culling
- `GetCenterPoint()` — returns centroid (used for Z-sorting depth)

**Point.h / Point.cpp**
Simple 2D screen point with depth: `int x`, `int y`, `float z`.
Can be constructed from a Vec4 (truncates x/y to int, keeps z as float).

### UI Screens

**Menu.h / Menu.cpp**
The main menu screen. Displays the 6 equation slots (Z1-Z6) with a selector.
On CG50: taller rows (28px), color indicator blocks on the right side showing
each function's graph color. On fx: compact 8px rows.
Handles: navigating equations, text editor, delete, draw (F6), VWindow (F3).

**EditTextState.h / EditTextState.cpp**
The equation text editor. Handles character input, cursor movement, delete,
and special buttons. Supports SHIFT key modifier for: Sqrt(, Asin(, Acos(,
Atan(, Exp(, 10^(. On CG50: uses `dsize()` for cursor positioning with the
proportional font. On fx: uses fixed fontWidth.

**VWindow.h / VWindow.cpp**
The View Window settings screen. Configurable settings:
- X/Y min/max ranges, X/Y grid resolution
- X/Y/Z scaling factors
- Camera yaw and pitch angles
- Camera position (x, y, z)
- Display options (axes, solid mesh, triangle mesh)
Uses `ftoa()` for float-to-string conversion (gint's sprintf doesn't support %f).
Default grid: 15x15 on CG50, 10x10 on fx. Default SolidMesh: on for CG50, off for fx.

**Grapher.h / Grapher.cpp**
The 3D graphing screen. The main rendering loop:
- `LoadFunctions()` — receives equations from Menu, allocates meshes, evaluates,
  builds indices. Calls `Reset()` each time (camera resets on every Draw).
- `Reset()` — sets up camera with yaw/pitch from VWindow. On CG50: adds a
  1.3x zoom-out for better initial view.
- `Proccess()` — projects all vertices via `cam.Project3Dto2D()`. Skipped
  when `projectionDirty` is false (camera hasn't moved).
- `Display()` — On CG50: collects all faces, Z-sorts back-to-front (painter's
  algorithm), draws filled colored surfaces with black edges. Colors per
  function: Z1=Blue, Z2=Red, Z3=Green, Z4=Orange, Z5=Purple, Z6=Teal.
  On fx: draws immediately without sorting, shows equation text labels at
  top-left (hidden during trace mode).
- `Input()` — On CG50: uses `getkey_opt(GETKEY_REP_ALL)` with fast repeat
  (150ms initial, 50ms repeat) for responsive held-key rotation.
  On fx: blocking `getkey()`. Both handle: rotation (arrows), panning (2/4/6/8),
  zoom (+/-), auto-zoom (F2), exit.

**GrapherOverlay.h / GrapherOverlay.cpp**
UI overlay drawn on top of the 3D graph:
- Trace mode (F1) — cursor moves in screen-space directions using normalized
  direction vectors from `View::GetScreenToWorldXY()`. Displays x/y/z
  coordinates using `ftoa()` for float formatting.
- Shows "Esc" button (F6) during trace mode, Trce/Auto buttons otherwise.
- Exit trace: F6 or EXIT key.

**ButtonUI.h / ButtonUI.cpp**
Simple button widget for the bottom row. Size: 64x14 on CG50, 20x7 on fx.

### Utility

**uString.h / uString.cpp**
Custom string class (like a simplified std::string). Heap-allocates an
`unsigned char*` buffer. Supports: assignment, copy, insert, erase, split,
pop_back, indexed access. Also provides static utilities: `ErrorPrint()`,
`Lenof()`, `ConvertToInt()`, `ConvertToFloat()`.

**ftoa.h**
Simple float-to-string converter. Needed because gint's `sprintf` doesn't
support `%f` on SH4 — the format specifier causes a TLB miss crash. Used by
GrapherOverlay (trace coordinates) and VWindow (settings display).

**cxxsupport.cpp**
C++ runtime support for gint's freestanding environment:
- `operator new` / `operator delete` — map to `malloc()`/`free()`
- Out-of-memory handler — displays "Out of memory!" on screen
- `__cxa_pure_virtual`, `__cxa_guard_*`, `__cxa_throw_bad_array_new_length`

## Build System

**CMakeLists.txt** — fxsdk dual-target build configuration. Lists all source
files, sets compiler flags (`-Os -fno-rtti -fno-exceptions -nostdinc++`),
links with gint, and generates:
- `3DGraphKen.g1a` for fx-9860G target
- `3DGraphKen.g3a` for fxCG50 target

**assets-fx/** — fx-9750GIII icon (30x19 BMP/PNG)
**assets-cg/** — CG50 icons (92x64 unselected + selected PNG)

## Data Flow: From Equation to Screen

1. User types `X^2+Y^2` in Menu → stored in `Function::equation` (uString)
2. User presses F6 → `Game::UpdateCurrentState` calls `Grapher::LoadFunctions`
3. `LoadFunctions` → `Function::SetGridRes` allocates Vec4 vertices/pixels
4. `Function::UpdateGrid` loops over grid, calls `Evaluate::Eval` at each
   (x,y) point → `SetXY` sets x/y in EVALD → `EvaluateD` parses and
   evaluates → returns z value → stored in `vertices[i].z`
5. Triangle indices are built connecting adjacent grid points
6. `Grapher::Proccess` → for each vertex, `View::Project3Dto2D` uses the
   cached viewProjMat to transform to screen coordinates → stored in `pixels[i]`
7. `Grapher::Display`:
   - **CG50**: Collects faces, Z-sorts, draws filled colored surfaces
   - **fx**: Draws wireframe immediately, shows equation labels
8. `Renderer::UpdateScreen` → `dupdate()` flips the VRAM to the LCD

## Tests

Host-side unit tests in `tests/` directory. Run with `make -f tests/Makefile test`.
Tests cover:
- **math3d**: Vec4/Mat4 operations, identity, multiplication, inverse
- **EVALD**: Equation parsing, variables, functions, error handling
- **clip**: Cohen-Sutherland line clipping against screen bounds
