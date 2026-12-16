
## 2r-w2zu (claude), 2026-12-12 22:14:22

Starts the task (sets byte +0x2F0, tail-calls vtable slot 3) when state is 1 or 3, or state 2 with +0x20 set, or state 3 with +0x18 clear.
The original tests state==1 and state==3 with two compares and re-tests state==3 later. Every form tried (one condition, switch, inline helper with switch or two ifs, a bool built in steps) either folds 1||3 into `lea eax,[rdx-1]; test eax,~2` or lays the blocks out differently.

## 2r-t05a (claude), 2026-12-16 14:05:34

Sibling methods in the same class (0x1404EF3D0, 0x1404EF4C0, 0x1404EF700, 0x1404EF850, 0x1404EF980, 0x1404EFA70) all inline the same helper:
`bool IsConnected() const { return nState == 1 || (nState == 3 && pResult != nullptr) || (nState == 2 && pPending != nullptr); }`

In 0x1404EF250 (virtual method in vtable 0x141737D88), the real source is `if (IsConnected() || (nState == 3 && pResult == nullptr)) { bRunning = true; Run(); }`.
That exact source compiles to 52 bytes (vs 53) and reproduces the dead second `cmp ..., 3; jne ret; cmp [rcx+0x18], 0; jne ret`!
Two remaining differences vs original:
1. Original keeps `cmp eax, 1; je; cmp eax, 3; je` (10 B) instead of `lea eax,[rdx-1]; test eax,~2; je` (10 B). Separate `if (nState == 1) { ...; return; } if (nState == 3) { ...; return; }` avoids the lea/test fold, as does splitting `IsConnected()` into two `if`s, but either kills the dead `cmp eax, 3` or keeps `cmp [rcx+0x18], 0` alive (61 B).
2. Original has `cmp eax, 2; jne L2; cmp [rcx+0x20], 0; jne RUN; ret; L2: cmp eax, 3` (53 B), whereas our 52-byte `IsConnected() || ...` jumps `cmp edx, 2; jne ret` and falls through from `cmp [rcx+0x20], 0` to `cmp edx, 3`. Reordering `IsConnected()` to `1 || (2 && pPending) || (3 && pResult)` reproduces the exact `cmp eax, 2; jne L2; cmp [rcx+0x20], 0; jne RUN; ret` block (59 B) but moves `3` after `2`.
Also tried: negated early-return `if (!IsConnected()) { if (nState != 3 || pResult) return; }`, `switch`, `GetState()` returning int, `goto`, sequential bool flags, `else if`, and nested `if`s in `IsConnected()`.
