# Rotation Pipeline Simplification

## Current Problem

Arrow keys don't consistently match screen direction. Pressing RIGHT sometimes
rotates the graph left (and vice versa) depending on the camera angle. Same
issue with UP/DOWN. This happens because the rotation pipeline has multiple
compounding layers that remap axes:

1. `View::Reset()` → `RotateGlobal(-90, 0, 0)` + `ScaleGlobal(1, -1, 1)`
   - Converts Z-up world to Y-down screen
   - This remaps ALL subsequent rotation axes
2. `Grapher::Reset()` → `RotateGlobal(pitch, 0, yaw)` from VWindow settings
   - Applied on top of the -90° hack
3. Arrow keys → `RotateGlobal(±5, 0, 0)` or `RotateGlobal(0, 0, ±5)`
   - These rotate around WORLD axes, not screen axes
   - After the -90° + scale + yaw/pitch, world axes no longer align with screen

The compound rotation chain means small changes (like flipping a sign) fix one
orientation but break another.

## Proposed Solution

Replace the compound rotation chain with a direct yaw/pitch camera model.

### State

The camera state becomes just two angles (plus zoom and position):

```
float yaw;      // horizontal rotation (turntable spin)
float pitch;    // vertical tilt (elevation angle)
float zoom;     // from View::Zoom()
Vec4 position;  // camera position for panning
```

### Build View Matrix

Instead of accumulating rotations with RotateGlobal, build the transformation
matrix from scratch each time the camera changes:

```cpp
Mat4 View::BuildViewMatrix(float yaw, float pitch, float zoom) {
    // Start with identity
    Mat4 m = mat4_identity();

    // 1. Apply pitch (tilt up/down) - rotate around X
    m = mat4_rotX(pitch) * m;

    // 2. Apply yaw (spin left/right) - rotate around Z
    m = mat4_rotZ(yaw) * m;

    // 3. Convert Z-up to screen coordinates (Z-up → Y-down screen)
    //    This replaces the -90° hack + ScaleGlobal(1,-1,1)
    //    Can be a fixed conversion matrix applied once
    Mat4 worldToScreen = ...; // single matrix that does the axis conversion
    m = worldToScreen * m;

    // 4. Apply zoom
    m = mat4_scale(zoom, zoom, zoom) * m;

    return m;
}
```

### Arrow Key Input

Arrow keys simply modify yaw/pitch and trigger a matrix rebuild:

```cpp
if (key == KEY_RIGHT) yaw += 5.0f;
if (key == KEY_LEFT)  yaw -= 5.0f;
if (key == KEY_UP)    pitch += 5.0f;
if (key == KEY_DOWN)  pitch -= 5.0f;

// Clamp pitch to prevent flipping
if (pitch > 89.0f) pitch = 89.0f;
if (pitch < -89.0f) pitch = -89.0f;

TransMat = BuildViewMatrix(yaw, pitch, zoom);
needUpdate = true;  // triggers inverse recalculation
```

### What This Eliminates

- `View::Reset()` compound rotation (-90° X + scale Y flip)
- `rotHist` (Vec4 tracking cumulative rotation) — yaw/pitch ARE the state
- The RotateGlobal calls in Grapher::Reset and Grapher::Input for arrow keys
- All axis confusion — RIGHT always increases yaw, UP always increases pitch

### What Stays

- `RotateGlobal()` method on Object — still used for mesh transforms if needed
- `ScaleGlobal()` — still used for VWindow axis scaling
- `GetInverse()` — still caches the inverse with dirty flag
- `viewProjMat` / `viewProjDirty` — still caches combined view-projection

### Changes Required

| File | Change |
|------|--------|
| View.h | Add `float yaw, pitch` members. Add `BuildViewMatrix()`. Remove `rotHist`. |
| View.cpp | Implement `BuildViewMatrix()`. Simplify `Reset()`. Remove `RotateGlobal` calls. |
| Object.h/cpp | Keep `RotateGlobal` but it won't be used for camera anymore |
| Grapher.cpp | Arrow keys modify `cam.yaw`/`cam.pitch` instead of calling RotateGlobal. Remove yaw sign compensation. |
| VWindow.cpp | `yawAngle`/`pitchAngle` feed directly into `cam.yaw`/`cam.pitch` |
| GrapherOverlay.cpp | Remove any rotHist references |
| View::DrawAxisGizmo | Works unchanged — reads from inverse matrix which is still valid |
| View::GetScreenToWorldXY | Works unchanged — reads from inverse matrix |

### Testing

The yaw/pitch → matrix → inverse pipeline is pure math. Can test:
- `BuildViewMatrix(0, 0)` gives the default top-down view
- `BuildViewMatrix(0, 45)` gives a 45° tilt
- `BuildViewMatrix(90, 0)` gives a 90° horizontal spin
- Arrow key increments produce consistent screen-space directions
- Pitch clamping at ±89° prevents gimbal lock at poles

### Pitch Clamping

Clamping pitch to ±89° (not ±90°) avoids gimbal lock at the poles. At exactly
90°, the yaw axis and the view direction become parallel, causing degenerate
behavior. 89° is visually indistinguishable from 90° but avoids the math issue.
