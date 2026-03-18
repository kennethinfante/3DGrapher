# 3DGrapherKen Source Code Guide

## Application Overview

This is a 3D function grapher for the Casio fx-9750GIII (and fx-9860G series).
The user enters equations like `X^2+Y^2` for Z, and the app renders a 3D
wireframe surface that can be rotated, zoomed, and traced.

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

## Source Files

### Core Application

**Main.cpp**
Entry point. Creates a heap-allocated `Game` object and runs the main loop:
UpdateCurrentState → RunCurrentState (Process → Display → Input) → repeat.

**Game.h / Game.cpp**
The top-level controller. Owns all major objects: Renderer, VWindow, Grapher,
Menu, EditTextState. Handles state transitions between screens (Menu → Grapher,
Menu → VWindow, etc.) via `UpdateCurrentState()`.

**GameStatus.h / GameStatus.cpp**
Abstract base class for all screens. Defines the interface: `Input()`,
`Proccess()`, `Display()` (pure virtual). Each screen inherits from this.
Also holds the `state` and `nextState` enums for screen transitions.

### 3D Math (Phase 1 rewrite)

**math3d.h / math3d.cpp**
Replaces the old Matrix.h/Vector.h. Defines two plain structs with zero heap
allocation:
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
- For a 10x10 grid: 100 vertices, 100 pixels, 162*2 = 324 indices

**View.h / View.cpp**
Inherits from Object. Represents the camera. Contains:
- `OrthMat` (Mat4) — orthographic projection matrix
- `rotHist` (Vec4) — cumulative rotation history (for UI display)
- `Project3Dto2D(Vec4)` — the hot path. Transforms a 3D vertex to 2D screen
  coordinates: applies VWindow scaling → multiplies by inverse view matrix →
  multiplies by orthographic projection → maps to screen pixels.
- `DrawLine3D()` — projects and draws a 3D line (used for axis display)
- `ViewBoundaries()` — sets the orthographic projection parameters
- `Zoom()` — scales the view boundaries

### Equation Evaluation

**Evaluate.h / Evaluate.cpp**
Thin C++ wrapper around the C-based EVALD evaluator. `Eval(equation, x, y)`
sets x/y values directly in EVALD's constants table via `SetXY()`, then calls
`EvaluateD()` on the equation string.

**EVALD.h / EVALD.c**
Third-party recursive descent expression parser (C. Bond, 1995/1999). Evaluates
mathematical expressions as strings. Key parts:
- `Consts[]` — predefined constants (Pi, e, x, y, X, Y, physics constants)
- `Funcs[]` — recognized functions (Sin, Cos, Tan, Exp, Ln, Sqr, Abs, etc.)
- `Vars[]` — user-defined variables (set via `=` in expressions)
- `EvaluateD()` — entry point. Tokenizes and recursively parses the expression
  through Level1-Level6 (assignment → addition → multiplication → power →
  unary → literals/functions)
- `SetXY()` — sets x/y/X/Y values in the Consts table (avoids sprintf issues)
- Custom `strtod`/`atof`/`isalnum` replacements to avoid newlib's ctype lookup
  table which is not initialized in gint's freestanding environment

**PROTOSD.H**
Prototypes and definitions for auxiliary math functions used by EVALD:
Lcm, Gcd, IIF (inline if). Also declares (but doesn't define) various math
function prototypes. The "D" stands for double-precision.

**auxconst.h**
Additional user-defined constants for EVALD (currently empty/commented out).

**auxfuncs.h**
Additional function entries for EVALD's function table: Gcd, Lcm, IIF.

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
- `GetGrid(x, y)` — converts 2D grid coordinates to a linear vertex index
- `CalculateSpaceRequired()` — estimates memory needed for the mesh

### Rendering

**Renderer.h / Renderer.cpp**
Thin wrapper around gint's display functions:
- `DrawLine()` → `dline()`
- `PrintTextMini()` → `dtext()` with mini font
- `PrintTextXY()` → `dtext()` with normal font
- `DrawBox()` → `drect()`
- `ClearScreen()` → `dclear(C_WHITE)`
- `UpdateScreen()` → `dupdate()`
- Holds `SCREEN_WIDTH` (128) and `SCREEN_HEIGHT` (64)

**Triangle.h / Triangle.cpp**
Represents a triangle face for rendering. Used in the display loop:
- `SetTriangle(A, B, C)` — sets the three corner Points
- `DrawEdges()` — draws the wireframe edges via Renderer
- `DrawSurface()` — fills the triangle (scanline rasterization)
- `GetNormal()` — computes the face normal (Vec4 cross product) for
  back-face culling
- `GetCenterPoint()` — returns the centroid

**Point.h / Point.cpp**
Simple 2D screen point with depth: `int x`, `int y`, `float z`.
Can be constructed from a Vec4 (truncates x/y to int, keeps z as float).
Used for screen-space triangle vertices.

### UI Screens

**Menu.h / Menu.cpp**
The main menu screen. Displays the 6 equation slots (Z1-Z6) with a selector.
Handles key input for navigating equations, opening the text editor, deleting
equations, drawing (F6), and opening View Window (F3). Contains the 6 Function
objects that hold the equations.

**EditTextState.h / EditTextState.cpp**
The equation text editor. Appears when the user selects an equation slot.
Handles character input, cursor movement, delete, and special variable/function
buttons (x, y, UnitStep, Ramp, Rect, Triangle, Signum, Sinc). Returns the
edited text to Menu when done.

**VWindow.h / VWindow.cpp**
The View Window settings screen. Lets the user configure:
- X/Y/Z min/max ranges
- X/Y grid resolution
- X/Y/Z scaling factors
- Camera position and angles (yaw, pitch)
- Display options (axes, solid mesh, triangle mesh)
Settings are stored in a `Settings` struct.

**Grapher.h / Grapher.cpp**
The 3D graphing screen. The main rendering loop:
- `LoadFunctions()` — receives the equation array from Menu, allocates meshes,
  evaluates equations, builds indices
- `Proccess()` — for each vertex of each drawable function, calls
  `cam.Project3Dto2D()` to compute screen coordinates
- `Display()` — for each triangle face, does back-face culling (normal.z test),
  draws wireframe edges and optionally filled surfaces
- `Input()` — handles rotation (arrows), panning (2/4/6/8), zoom (+/-),
  auto-zoom (F2), exit
- `AutoZoom()` — automatically sets scaling and camera position based on
  the z-range of the computed vertices

**GrapherOverlay.h / GrapherOverlay.cpp**
UI overlay drawn on top of the 3D graph:
- Trace mode (F1) — shows a cursor that moves across the surface, displaying
  x/y/z coordinates. Re-evaluates the equation at the cursor position.
- Axis labels — draws 3D axes (x, y, z) with labels projected to screen space
- Button bar at bottom (Trce, Auto)

**ButtonUI.h / ButtonUI.cpp**
Simple button widget for the bottom row. Handles position, text label, key
trigger, and rendering (draws text with an inverted box when active).

### Utility

**uString.h / uString.cpp**
Custom string class (like a simplified std::string). Heap-allocates an
`unsigned char*` buffer. Supports: assignment, copy, insert, erase, split,
pop_back, indexed access. Also provides static utilities: `ErrorPrint()`
(displays error message and waits for keypress), `Lenof()`, `ConvertToInt()`,
`ConvertToFloat()`.

**CommonUtil.h / CommonUtil.cpp**
CPU speed control stubs. On the old Casio SDK these wrote to hardware clock
registers. On gint, they are no-ops since gint manages the clock. Called in
Grapher::Proccess/Display but do nothing.

**cxxsupport.cpp**
C++ runtime support for gint's freestanding environment:
- `operator new` / `operator delete` — map to `malloc()`/`free()`
- Out-of-memory handler — displays "Out of memory!" on screen
- `__cxa_pure_virtual` — handler for pure virtual function calls
- `__cxa_guard_*` — static local variable initialization guards
- `__cxa_throw_bad_array_new_length` — bad array length handler

### Old Files (no longer compiled)

**Matrix.h / Matrix.cpp** — Replaced by math3d.h. General NxM matrix with
heap-allocated `float**`. Each matrix did 5+ malloc calls. Caused heap
exhaustion on the calculator.

**Vector.h / Vector.cpp** — Replaced by Vec4 in math3d.h. Inherited from
Matrix, so every vector also did 5 malloc calls.

## Build System

**CMakeLists.txt** — fxsdk build configuration. Lists all source files,
sets compiler flags (`-Os -fno-rtti -fno-exceptions -nostdinc++`), links
with gint, and generates the .g1a add-in file.

## Data Flow: From Equation to Screen

1. User types `X^2+Y^2` in Menu → stored in `Function::equation` (uString)
2. User presses F6 → `Game::UpdateCurrentState` calls `Grapher::LoadFunctions`
3. `LoadFunctions` → `Function::SetGridRes(10,10)` allocates 100 Vec4 vertices
4. `Function::UpdateGrid` loops over 10x10 grid, calls `Evaluate::Eval` at
   each (x,y) point → `SetXY` sets x/y in EVALD → `EvaluateD` parses and
   evaluates → returns z value → stored in `vertices[i].z`
5. Triangle indices are built connecting adjacent grid points
6. `Grapher::Proccess` → for each vertex, `View::Project3Dto2D`:
   - Scale by VWindow settings
   - Multiply by inverse view matrix (camera transform)
   - Multiply by orthographic projection matrix
   - Map to screen pixel coordinates → stored in `pixels[i]`
7. `Grapher::Display` → for each triangle:
   - Look up 3 pixel positions from indices
   - Compute face normal for back-face culling
   - Draw wireframe edges (and optionally filled surface)
8. `Renderer::UpdateScreen` → `dupdate()` flips the VRAM to the LCD
