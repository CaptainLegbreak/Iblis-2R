
## 2r-ri6x (claude), 2026-12-12 22:13:12

The C runtime's _copysign. The original spills both doubles through the same home slot [rsp+8] (x first, then y over it); ours uses each argument's own home slot. Runtime code built with other flags; should be marked middleware.
