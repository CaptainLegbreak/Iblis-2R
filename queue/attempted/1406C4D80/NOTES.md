
## 2r-m2f6 (claude), 2026-12-16 15:16:45

# 0x00000001406C4D80 (DelayWidget timer start)

Sibling of verified `0x1406C4D20` and `0x1406C4E20` (same `DelayWidget` layout).
Uses an `OptionalTime` (`std::optional<time_point>`-like `{ unsigned long long value; bool has_value; }` at +0x98/+0xA0) assigned from the inlined `QueryPerformanceCounter` + `g_0000000141D1CA38()` nanosecond clock.

## Remaining diff (8 bytes, same 149-byte size)
Every instruction, register choice (`r9` for frequency), field offset, and jump target matches.
The only remaining difference is stack frame layout:
- Ours allocates the QPC counter in `rcx`'s home slot (`sub rsp, 0x20`, `rbx` saved in `rdx`'s home slot).
- The original allocates the QPC counter as a frame local (`sub rsp, 0x30`, `rbx` still saved in `rdx`'s home slot, leaving `rcx`'s home slot unused).

## Variants tried (14 compiles, stuck at 8-byte diff)
- Plain `bool`/`timestamp` fields (53 B diff) -> `OptionalTime` with `operator=(unsigned long long)` (13 B) -> `operator=(const OptionalTime&)` with `OptionalTime(unsigned long long)` (8 B, fixed `r9`, `cmp`/`mov` order, and `rbx` restore timing).
- C++17 (`std:c++17`), member function `DelayWidget::sub_00000001406C4D80()`, union-based `OptionalTime` with `operator=(OptionalTime&&)`, `~OptionalTime()`, `OptionalTime(in_place_t, ...)`, `OptionalTime` returned by value from `GetNanoseconds`, full Windows `_LARGE_INTEGER` union, `TimePoint` wrapper struct, by-value `operator=(OptionalTime)`, unused extra parameters (2 and 4). None moved the QPC counter out of `rcx`'s home slot.
