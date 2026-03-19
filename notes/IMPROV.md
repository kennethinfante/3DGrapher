# Improvements

See the LOGS.md on which ones were actually implemented

## Usability

* Show the equation on the graph screen — currently you can't see what's being graphed once you're in the 3D view
* Multiple function colors — use dithering patterns (checkerboard, stripes) to distinguish Z1-Z6 since it's monochrome
* Faster rotation — hold-to-repeat using keydown() polling instead of blocking getkey(), so you can spin the graph smoothly
* Undo camera — store the previous camera state so EXIT from graph doesn't lose your rotation angle if you re-enter

## Rendering

* Proper line clipping — the artifacts you saw earlier (lines extending off-screen) are from triangles with extreme projected coordinates. A 2D clip to screen bounds before drawing would fix this
* Z-sorting — sort faces back-to-front by depth so solid mesh rendering looks correct from all angles
* Adaptive grid resolution — auto-pick grid density based on available memory instead of the hardcoded 17928-byte estimate

## Math / Equations

* Pi constant — add Pi to EVALD's constants table so you can type Sin(Pi*x)
* More functions — abs(), min(), max() are common for interesting surfaces
* Error display — show the EVALD error message on screen when an equation fails to parse, instead of silently failing

## Technical

* Remove the old Matrix class — Matrix.h/.cpp are still in the project from before the Mat4/Vec4 rewrite. If nothing uses them anymore, they can be deleted
* Remove unused EVALD.h ErrMsgs — still generates an unused-variable attribute tag in every translation unit
* Shrink the binary — the old Matrix class and unused code inflate the .g1a file size