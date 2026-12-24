
## 2r-lym7 (claude), 2026-12-12 22:57:50

# CRT _RTC_Initialize / _RTC_Terminate

Walks the RTC initializer table (both bounds at the same address, so it is empty) and calls each non-null entry.
The original was built with Control Flow Guard: each call is `mov rax,[rbx]; call [__guard_dispatch_icall_fptr]`
(the pointer at 0x14154F230), and the loop is entered at its test. The matcher compiles without /guard:cf,
so ours calls through rax directly and tests before the loop. Needs /guard:cf support in the toolchain.
