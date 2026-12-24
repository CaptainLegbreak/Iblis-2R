
## 2r-m14k (claude), 2026-12-22 10:17:08Z

Timer run. 3 bytes left: the first time value (stamp * 100 + 1970 offset) is computed in rax, the original has it in rcx
before `cmp [due]; jle`. Everything else, both prologue shapes and the shared rsi constant, is equal.
Tried: due compare spelled five ways (<=, !(>), local, swapped, bool helpers by value and by reference), the sum
split into two statements, the time value signed or unsigned, FILETIME local shared by both calls (needed) or per call,
the stamp union outer or inner, the repeat branch in either order and as an early return.
Not tried: a profile with a different callee order, a chrono-like time_point wrapper with a conversion constructor.
