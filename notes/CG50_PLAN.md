# CG50 Color Target Plan

## Overview

Add CG50 (fx-CG50 / Graph 90+E) as a second build target alongside fx-9750GIII.
fxsdk supports dual targets natively: `fxsdk build-fx` and `fxsdk build-cg`.

## Screen Differences

| | fx-9750GIII | CG50 |
|---|---|---|
| Resolution | 128x64 | 396x224 |
| Colors | Monochrome (C_BLACK/C_WHITE) | RGB565 (65536 colors) |
| RAM | ~60KB total | ~512KB+ |
| VRAM | 1KB | ~172KB (396x224x2) |

## Changes Required

### 1. CMakeLists.txt — Add CG target (Easy)

Add `fxsdk_declare_cg_target()` alongside the existing fx target. Both share
the same source files. Use compile definitions to branch:

```cmake
fxsdk_declare_fx_target(3DGrapherKen ...)
fxsdk_declare_cg_target(3DGrapherKen ...)
```

fxsdk automatically defines `FX9860G` for fx builds and `FXCG50` for cg builds.

### 2. Renderer — Color support (Medium)

The Renderer class wraps all display calls. Add color parameters:

```cpp
#ifdef FXCG50
  void DrawLine(int x1, int y1, int x2, int y2, int color = C_BLACK);
  void FillRect(int x1, int y1, int x2, int y2, int color);
#else
  void DrawLine(int x1, int y1, int x2, int y2, bool inBlack = true);
#endif
```

On CG50, `dline()`, `drect()`, `dtext()` accept RGB565 color values directly.

### 3. Multiple Function Colors (Easy, CG50 only)

Assign a fixed color to each function slot:

```
Z1 = C_BLUE    (0x001F)
Z2 = C_RED     (0xF800)
Z3 = C_GREEN   (0x07E0)
Z4 = C_RGB(255, 165, 0)  // orange
Z5 = C_RGB(128, 0, 128)  // purple
Z6 = C_RGB(0, 128, 128)  // teal
```

Pass the function index to the rendering loop so `DrawEdges` and `DrawSurface`
use the correct color. On fx-9750GIII, color is ignored (always black/white).

On CG50, equation labels on the graph screen are NOT needed since functions
are distinguished by color. On fx-9750GIII, keep the text labels since there
is no color.

### 4. Z-Sorting (CG50 only)

Previously removed from fx target due to RAM constraints. On CG50, re-enable:

- Collect all visible faces into an array with their average Z depth
- Sort back-to-front (painter's algorithm)
- Draw in sorted order

With 6 functions at 20x20 grid = ~4300 faces max. At ~12 bytes per sort entry,
that's ~51KB — fits in CG50's RAM but not fx's.

Guard with `#ifdef FXCG50`:
```cpp
#ifdef FXCG50
  // collect, sort, draw
#else
  // draw immediately (current fx behavior)
#endif
```

### 5. Higher Grid Resolution (CG50 only)

Default grid resolution for CG50: 20x20 (vs 10x10 on fx).

Memory per function at 20x20:
- 400 Vec4 vertices = 6,400 bytes
- 400 Vec4 pixels = 6,400 bytes
- 1,444 indices = 5,776 bytes
- Total: ~18.5KB per function

6 functions at 20x20 = ~111KB. Fits in CG50's RAM.

Set defaults in VWindow.cpp:
```cpp
#ifdef FXCG50
  grapherSettings.xGridRes = 20;
  grapherSettings.yGridRes = 20;
#else
  grapherSettings.xGridRes = 10;
  grapherSettings.yGridRes = 10;
#endif
```

### 6. UI Layout for 396x224 (Medium)

All hardcoded pixel positions need CG50 variants:

- **Button positions** — F-key buttons at bottom: Y = 224-14 instead of 56
- **Button width** — 396/6 = 66px per button instead of 21px
- **Axis gizmo** — position at (396-20, 20) instead of (128-14, 14)
- **Equation labels** — not shown on CG50 (colors distinguish functions)
- **Trace coordinates** — more room, can show more decimal places
- **VWindow settings** — larger font, more items visible at once
- **Menu equation editor** — more characters visible per line
- **Error messages** — can use larger font

Use `Renderer::SCREEN_WIDTH` and `Renderer::SCREEN_HEIGHT` which should be
set per target:
```cpp
#ifdef FXCG50
  static const int SCREEN_WIDTH = 396;
  static const int SCREEN_HEIGHT = 224;
#else
  static const int SCREEN_WIDTH = 128;
  static const int SCREEN_HEIGHT = 64;
#endif
```

### 7. Fonts (CG50 only)

CG50 supports multiple font sizes via gint's `dfont()`. Use larger fonts
for menus and settings, mini font for dense info like trace coordinates.

### 8. CG50 Icon

CG50 addins need a 112x64 icon (vs 30x19 for fx). Create or convert the
calculator_graph.PNG to the correct size.

### 9. Triangle Surface Shading (CG50 nice-to-have)

With color available, can shade triangles based on their normal direction
relative to a light source. Gives a 3D lighting effect:

- Faces facing the light = brighter color
- Faces away from light = darker shade
- Use the normal vector (already computed for backface culling)

This makes surfaces look much more 3D than wireframe alone.

## Conditional Compilation Pattern

```cpp
#ifdef FXCG50
  // CG50-specific code (color, larger screen, more RAM)
#else
  // fx-9750GIII code (monochrome, 128x64, limited RAM)
#endif
```

Keep shared logic (math, evaluation, mesh, camera) unchanged. Only branch
for display, UI layout, and memory-dependent features.

## Implementation Order

1. Add CG target to CMakeLists.txt and get it building
2. Adjust Renderer for color API + screen size constants
3. Adjust UI layout (buttons, text positions) for 396x224
4. Add function colors
5. Enable Z-sorting for CG50
6. Increase default grid resolution
7. Create CG50 icon
8. (Optional) Triangle shading

## Files That Need #ifdef Branches

- CMakeLists.txt — add cg target
- Renderer.h/cpp — color params, screen size constants
- Grapher.cpp — equation labels (fx only), z-sorting (cg only), grid defaults
- GrapherOverlay.cpp — trace display positions, button positions
- ButtonUI.cpp — button size/position
- VWindow.cpp — default settings (grid res, screen dimensions)
- Menu.cpp — layout positions
- EditTextState.cpp — layout positions
- Triangle.cpp — DrawEdges/DrawSurface color param
- View.cpp — gizmo position
