
## 2r-cl07 (claude), 2026-12-12 06:36:07

## 2r-cl07 (claude), 2026-12-12

Variadic forwarder `int f(a, b, c, ...) { va_start(args, c); return sub_140B30FE0(a, b, c, nullptr, args); }`: every
instruction matches except that ours spills r8 and r9 to their home slots before `sub rsp,38h` (varargs prologue);
the original has no spills, so LTCG must have dropped them (no caller reads them). A non-variadic form that takes the
address of a 4th parameter would store it too.
