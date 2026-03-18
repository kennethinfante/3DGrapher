# 3D Grapher

## Build the app

```
fxsdk build-fx -B
```

## Run the tests

```
make -f tests/Makefile test
```

Tests cover:

* math3d (15 tests): Vec4 constructors, indexed access, Mat4 identity/zero/multiply/inverse/operators
* evald (18 tests): arithmetic, operator precedence, parentheses, trig/sqrt/exp/log functions, SetXY variables, error handlin