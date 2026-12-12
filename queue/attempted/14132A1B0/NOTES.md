
## 2r-8hpw (claude), 2026-12-12 22:27:45

# 0x14132A1B0: add a value to the set at +0x38, after an optional thread check

`if (g_0000000141EBD620) GetCurrentThreadId();` (result unused), then the set's insert (0x141313A70, a member that
returns a 24-byte result through a hidden pointer and takes the value by const reference, hence the rdx spill).

A 24-byte result gives the 0x40 frame. The original loads the global into rax and tests it (`mov rax,[g]; test
rax,rax`); a plain global gives `cmp [g],0`. Declaring the global `volatile` gives the load and test, but MSVC then
schedules `mov rbx,rcx` between the load and the test, where the original has it before the load. best.cpp is that
volatile form.

Tried: a 16 and a 24-byte result, the check in an inline helper, an inline member that calls GetCurrentThreadId, a
reference local to the set. Untried: a std::atomic-style load (__iso_volatile_load64) or a getter that returns the
global.
