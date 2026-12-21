
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:02:05Z

# 0x1415C35F0 (lane 2, 2r-s48u, Dec 21)

Not attempted beyond a placeholder: it is the compiler's exit-time destructor (`??__F`) for a static object at
0x142614FF0 whose layout needs virtual inheritance to reproduce. In order it: destroys the text writer at
0x142615060 (0x1403265B0, the stream buffer); while unwinding the stream part sets the virtual base's vtable through
the vbtable at 0x142615058 (offset read from [vbptr+4]) to 0x141732110 and stores 0x1417320E0 at 0x1426150C8 (the
virtual base's own vtable); frees the two owned strings at 0x142615030 and 0x142615008 (only when capacity >= 0);
then releases the shared pointer whose control block is at 0x142614FF8 (weak test `n - 1 == 0`).
So the object is { shared_ptr; string; string; an ostream-like class with a virtual base and a 0x1403265B0 buffer }.
Writing it needs a class with a virtual base so MSVC emits the vbptr store; a placement-new into the marked global
plus a marked `??__F` thunk (MATCHING_LESSONS "A global's dynamic initializer") is the likely route. The 72- and
58-byte functions around it (0x1415C3410-0x1415C38F0) are sibling exit-time destructors.
