# Rotation Conversation
```
Q: so from what I understand, there are 2 spaces, the world and screen? The world is basically the local space since we don't have multiple objects, the world is like the axis of the graph itself
```

Yes, exactly. There are two spaces:

World space — the graph's own coordinate system. X, Y, Z axes are fixed to the graph. The function z = f(x, y) lives here. This doesn't move.

Screen space — what you see on the calculator display. X is right, Y is down, Z is depth (into the screen). This is determined by the camera's orientation.

The camera's TransMat is the bridge between them. TransMat⁻¹ (the view matrix) transforms world points into screen points for rendering.

When you press RIGHT, RotZ(-5) rotates the camera around world Z — the graph's vertical axis. The graph stays still, the camera orbits around it. But since the camera moves, the graph appears to spin on screen.

```
Q: if there's a camera, why are we still experience the swithing bug? because the camera is the one moving, correct? not the graph itself. we just make it appear the graph is the one moving for rendering purpose
```

Great question. The camera IS moving consistently in world space — RotZ(-5) always orbits it the same direction around the graph's vertical axis. The camera doesn't know or care about pitch. That part is correct.

The problem is your perception. Think of a clock on a wall:

* From the front: hands go clockwise
* Walk behind the glass wall, look at the same clock from behind: hands appear counterclockwise

Same clock, same movement, different appearance — because you're viewing from the opposite side.

That's exactly what happens when you tilt past 90°. You've moved the camera from "above" the XY plane to "below" it. The camera's orbit direction around world Z hasn't changed, but you're now watching it from the other side. Your screen's left/right is mirrored relative to the graph, so the same orbit appears reversed.

So the rotation code is technically correct — the camera always orbits the same way. The "bug" is a UX question: **should RIGHT always mean the same world-space direction (consistent camera orbit), or always mean the same screen-space direction (consistent visual appearance)?**

If you want consistent visual appearance (RIGHT = always counterclockwise on screen), you need to either:

* Clamp pitch so you never view from below
* Detect the flip and reverse the sign when below

The current code does neither, so the user sees the apparent reversal.

```
Q: Woah, that's a great analogy. Can you try to do the # 2?
```

The key is checking inv(1,2) — the Z axis's screen Y component. When it's negative, Z points up on screen (normal). When positive, Z points down (flipped — viewing from behind the clock)

```
// Grapher.cpp
    case KEY_RIGHT:
    {
        // Flip yaw direction when viewing from below the XY plane
        // (like watching a clock from behind — compensate so RIGHT
        // always appears counterclockwise on screen)
        float flip = cam.GetInverse()(1,2) >= 0 ? -1.0f : 1.0f;
        cam.RotateGlobal(0, 0, -5 * flip);
        break;
    }
    case KEY_LEFT:
    {
        float flip = cam.GetInverse()(1,2) >= 0 ? -1.0f : 1.0f;
        cam.RotateGlobal(0, 0, 5 * flip);
        break;
    }
```

That's it. When inv(1,2) >= 0, Z points down on screen (viewing from below the clock), so we flip the sign. When inv(1,2) < 0, Z points up (normal), no flip needed. The UP/DOWN keys don't need this fix since they tilt the view and don't have the same reversal issue.

```
Q: in your call of cam.GetInverse()(1,2) >= 0 ? -1.0f : 1.0f;, what is (1, 2)? GetInverse does not have arguments
```

GetInverse() returns a Mat4&. The (1,2) is calling Mat4::operator()(int row, int col) on the returned matrix — accessing row 1, column 2. It's chained:

```
cam.GetInverse()   →  returns Mat4&
               (1,2)  →  calls Mat4::operator()(1, 2)  →  returns the float at row 1, col 2
```

That element is the Z axis's screen Y component — what the gizmo uses to draw the Z axis vertical direction.

```
Q: should we use a form of modulo operation instead of just checking if >= 0?
```

No, the matrix check is actually better. Here's why:

* Matrix check (inv(1,2)): reads the actual geometric state — is Z pointing up or down on screen right now? Ground truth, always accurate.

* Modulo on rotHist: would check if accumulated pitch crossed 90° (e.g., rotHist(0) % 360 in the 90-270 range). But rotHist is a sum of increments that drifts from reality over time, as we discussed. You'd be checking an approximation, not the real orientation.

The matrix doesn't lie — it is the camera's orientation. No accumulation errors, no modulo edge cases around 0/360 boundaries.

```
Q: so the inv(1,2) returns Z which is either 1 or 0, hence we don't need modulo for that?
```

Not exactly. inv(1,2) returns a float, not just 1 or 0. It's the Z axis's projection onto the screen Y axis — it varies continuously as you tilt.

* Pitch = 0° (top-down): inv(1,2) ≈ -1.0 (Z fully up on screen)
* Pitch = 45°: inv(1,2) ≈ -0.707 (Z partially up)
* Pitch = 89°: inv(1,2) ≈ -0.017 (Z barely up)
* Pitch = 90°: inv(1,2) ≈ 0.0 (Z horizontal — the threshold)
* Pitch = 91°: inv(1,2) ≈ +0.017 (Z barely down — flip triggers)
* Pitch = 135°: inv(1,2) ≈ +0.707 (Z partially down)

We just care about the sign — negative means Z points up on screen (normal), positive means Z points down (viewing from below). That's why >= 0 is all we need.

```
Q: oh ok, yeah, i see that rotHist is incremented everytime we call rotateglobal which is everytim we press the keys.. is the drifting happenns because of the use of rounded PI? what is your alternative to use rothist? do not change code, just tell me
```

The drift isn't from rounded PI. It's because Euler angle addition isn't commutative.

If you rotate Z by 30°, then X by 20°, that's a different orientation than X by 20° then Z by 30°. But rotHist just sums them: rotHist(0) = 20, rotHist(2) = 30 — same result regardless of order. It loses the sequence information.

After many mixed RIGHT/UP presses, rotHist(2) says "total Z rotation = -135°" but the actual effective yaw of the compound matrix could be quite different. The UP key uses rotHist(2) to decompose its tilt direction, so it tilts in an increasingly wrong direction.

The alternative: don't track angles at all. Extract what you need directly from the matrix. Just like we did with inv(1,2) for the flip detection. The matrix is always the ground truth. If UP needs to know the current yaw to decompose the tilt, extract the effective yaw from the matrix instead of reading a drifting accumulator.

```
Q: ok, do that fix of extract directly from a matrix, but then don't apply clamping. It should be visually consistent. Also fix it such that we don't make a testable function yet, it's hard to follow once you extract it to a function
```
Two changes: 
* RIGHT/LEFT: flip detection via inv(1,2) — compensates for the "clock from behind" effect
* UP/DOWN: replaced cam.GetRotHist()(2) with atan2(m(1,0), m(0,0)) — extracts the true effective yaw directly from the transformation matrix. No drift, no degree-to-radian conversion (atan2 returns radians directly).

The atan2 matrix extraction — only UP and DOWN. RIGHT and LEFT don't use yaw decomposition, they rotate purely around world Z with the flip detection.

Let me show what each key uses:

|Key |	Technique |
|RIGHT |	inv(1,2) flip detection (clock-from-behind fix) |
|LEFT |	inv(1,2) flip detection (same) |
|UP |	atan2(m(1,0), m(0,0)) yaw extraction (drift fix) |
|DOWN |	atan2(m(1,0), m(0,0)) yaw extraction (same) |

RIGHT/LEFT don't need atan2 because they just spin around world Z — no decomposition needed. UP/DOWN don't need the flip detection because the atan2 extraction already reflects the true orientation including any flip.

```
Q:
Proceed with testable functions
```

math3d.h/cpp — two new testable functions:

* yaw_flip(inv) — returns +1 or -1 based on whether Z points up or down on screen
* extract_yaw(m) — extracts effective yaw from the matrix via atan2

Grapher.cpp — arrow keys now use these functions instead of inline logic and rotHist

test_math3d.cpp — 8 new tests covering both functions (boundary cases, standard angles, edge case at exactly 0)