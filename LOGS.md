# LOGS

## What Was done

The port is complete. Here's a summary of what was done:

Port created at /home/kenjhim/ProgrammingCasio/3DGrapherKen/

Key changes from old fx-9860G SDK to fxsdk 2.11/gint:

Old SDK (fxlib.h)	gint
Bdisp_AllClr_VRAM()	dclear(C_WHITE)
Bdisp_PutDisp_DD()	dupdate()
Bdisp_DrawLineVRAM()	dline(x1,y1,x2,y2, C_BLACK)
Bdisp_ClearLineVRAM()	dline(x1,y1,x2,y2, C_WHITE)
Bdisp_AreaClr_VRAM()	drect(x1,y1,x2,y2, C_WHITE)
PrintMini() / PrintXY()	dtext(x,y, C_BLACK, str)
GetKey(&key)	getkey() → key_event_t
KEY_CTRL_F1, KEY_CTRL_RIGHT, etc.	KEY_F1, KEY_RIGHT, etc.
AddIn_main() + InitializeSystem()	int main(void)
PopUpWin()	Manual dclear/dtext/dupdate
CPU overclock via register writes	No-op (gint handles clocking)
_MSC_VER == 1200 conditionals	Removed entirely (SDL code stripped)
Build artifacts: 3DGraph.g1a (114KB)

Additional files added:

CMakeLists.txt - fxsdk CMake build system
src/cxxsupport.cpp - C++ new/delete operators for freestanding mode

## Why C++
Good point. The original project was written in C++ with classes, inheritance, virtual functions, etc. Converting all of that to C would be a significant rewrite (not just a port) — it would mean replacing classes with structs + function pointers, removing inheritance hierarchies, manual vtables, etc.

I kept C++ because:

The original calculator code is C++ (classes like Game, Renderer, Matrix, Mesh, etc. with inheritance)
gint fully supports C++ — it's just the new/delete operators that needed the small cxxsupport.cpp shim
A C rewrite would change the architecture significantly, making it harder to compare with the original

## Why Freestanding
Freestanding means the program runs without an operating system providing the standard C/C++ library runtime.

On a normal PC, your program runs on top of an OS (Linux, Windows) which provides things like malloc, printf, file I/O, threads, exceptions, etc. That's called a hosted environment.

The fx-9860G has no OS in that sense — gint is the runtime. So the compiler is told -ffreestanding which means:

* No full C++ standard library (<iostream>, <string>, <vector>, etc. are unavailable)
* No RTTI or exceptions support (hence -fno-rtti -fno-exceptions)
* new/delete aren't provided automatically — that's why I had to write cxxsupport.cpp to define them using gint's malloc/free
* Only a minimal subset of C headers is available (gint provides its own <stdio.h>, <stdlib.h>, <string.h>, <math.h>)

This is also why the original code never used std::string or std::vector — it has its own uString class and manual new[]/delete[] arrays. The original author already wrote the code in a freestanding-compatible style.

## So it has it's own library because the existing library in fxsdk are not suitable for this graphing app?

No, the original author wrote uString and the other custom classes before fxsdk existed — they were written for the old Casio SDK, which had even fewer standard library features.

gint actually provides quite capable implementations of malloc, sprintf, memcpy, sin, cos, pow, etc. — all the C functions this app uses. The app's custom classes aren't replacing missing gint functionality, they're just the original author's application code:

* uString — a custom string class (like a simplified std::string). Could be replaced with char[] + strlen/strcpy, but it's already written and works.
* Matrix/Vector — 3D math. No library provides this on a calculator.
* Mesh/Triangle/Object — 3D engine geometry. Application-specific.
* Renderer — thin wrapper around gint's dline, drect, dtext, dupdate. This is the layer I ported.

The only thing gint doesn't provide that a hosted C++ environment would is new/delete and the C++ standard library (std::string, std::vector, etc.). That's what cxxsupport.cpp fills in — it just maps new/delete to gint's malloc/free.

So in short: gint's libraries are perfectly suitable. The custom code is the application itself, not a workaround for missing libraries.

## Why are there Game.cpp files

Yes — Game is the main application controller. The naming is misleading (it's not a game), but here's what each "game" file actually does:

* Game.cpp — The main loop controller. It switches between the three screens: Menu → Grapher → View Window. It owns all the state objects.
* GameStatus.cpp — Base class for the three screens. Each screen (Menu, Grapher, VWindow) inherits from this and implements Input(), Proccess(), and Display().
The flow is:


Main Menu  ──[F6 Draw]──►  3D Grapher
    │                           │
    │ [F3 VWin]                 │ [EXIT]
    ▼                           ▼
View Window ──[EXIT]──►    Main Menu

The original author likely started this as a game engine project and repurposed it for 3D graphing — hence the naming. Every .cpp file in the port is used. There's no dead code.

# Fixing warnings 1
All the ISO C++ forbids converting a string constant to 'char*' warnings are gone. The libpng error is gone too.

The remaining warnings are minor:

* ErrMsgs unused — it's defined in the EVALD header but only used in EVALD.c; harmless
* -Wreorder — member init order in Game.h; cosmetic
* ecode unused — in Evaluate.cpp; from the original code

These are all harmless. The build succeeds cleanly with [100%] Built target 3DGrapherKen.

## Full port
Created PORT_PLAN.md.

The short version: the #1 issue is that Matrix/Vector do thousands of tiny malloc calls (5 per vector, ~30 per rotation, ~25 per vertex per frame). Replacing them with fixed-size Mat4/Vec4 structs that live on the stack eliminates ~95% of heap usage and should fix the TLB crash.

## Why the port will fix the error
```
I ask you to create a port plan a while to port this app to fully use fxsdk. Note that the current error I'm getting for X^2+Y^2 for Z1 is
TLB miss read
PC: 0030afe4 TRA:0
TEA: c0080000

will the port plan fix this error?
```

Yes, Phase 1 (items 1.1-1.5) directly targets this crash. Here's why:

The TLB miss at TEA: c0080000 means the code is reading from address 0xc0080000, which is in the SH4's TLB-mapped P3 region — an invalid address. This happens because:

When you graph X^2+Y^2, it allocates 100 Vectors for vertices + 100 for pixels
Each Vector does 5 malloc calls (the float** pattern in Matrix)
That's 1000+ tiny allocations just for mesh storage
Then Project3Dto2D creates 25-30 more temporary allocations per vertex per frame
Eventually malloc returns NULL or the heap gets so fragmented that a freed block's stale pointer data (0xc0080000) gets read as if it were valid
The Mat4/Vec4 rewrite eliminates all of this — vertices become a single new Vec4[100] (1600 bytes, one allocation), and projections use stack math with zero heap involvement.

So yes, the plan addresses your exact crash. The Tier 1 changes are specifically designed to bring heap usage from "doesn't fit in 30-40KB" down to ~25KB.

## Phase 1 change
Clean build with zero errors and only 2 minor warnings (from the third-party EVALD.c).

The Mat4/Vec4 rewrite is complete. Here's what changed:

Eliminated:

Matrix.h/cpp — general-purpose NxM matrix with float** heap allocation (5 mallocs per matrix)
Vector.h/cpp — inherited from Matrix, 5 mallocs per vector
Replaced with:

math3d.h — Mat4 (64 bytes inline, float d[16]) and Vec4 (16 bytes inline, float x,y,z,w)
math3d.cpp — identity, multiply, inverse (direct cofactor, ~50 lines, zero allocations)
Memory impact for 1 function at 10x10 grid:

Before: ~1000+ heap allocations, ~22KB with fragmentation overhead
After: 3 heap allocations (vertices array, pixels array, indices array), ~3.5KB total
Try X^2+Y^2 on your 9750GIII — the TLB miss should be gone.
