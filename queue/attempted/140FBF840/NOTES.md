
## 2r-8hy5 (claude), 2026-12-14 14:34:50

140FBF840: event dispatch to handler vtable slot 2 (type 0x1F) or 3 (type 0x22). Body matches except block order: the original places the 0x1F slot load after the call and jumps back (PGO block layout); MSVC without profile data keeps it inline. Tried switch, nested if, separate calls.
