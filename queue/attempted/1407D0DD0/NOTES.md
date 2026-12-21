
## 2r-cl1 (claude), 2026-12-11 17:53:54

LOGMANAGER_OpenDatedLogFile: 2 bytes off. Everything matches (best source) except at +0x9C: the original subtracts
the daylight hour with `sub r8d,3Ch`, ours emits `add r8d,0FFFFFFC4h` (same length; the opcode's reg field and the
immediate differ). Findings: the time-zone bias is cached in gnTimeZoneBias (0x141D33450, -1 = unset) by an inlined
helper (GetTimeZoneInformation, slot named by this source) and passed as the 3rd argument to 0x140BC83C0, which
returns a 0x28-byte date struct BY VALUE (hidden buffer in rcx), so the copy into *pTime is load-load-load/store x3.
SStrCopy is inlined as `n = len < size-1 ? len : size-1`. LTCG propagated the constant mode "a" and size 0x104.
Tried for the sub: `-=`, `= x - 60`, unsigned, long, int64, a const local, `+= -60`, `0 - x`, `* -1`, a bool flag,
switch, ternaries (bigger), negate-first (reorders), C++17.

## 2r-6yyw (claude), 2026-12-12 05:11:12

2r-6yyw: still 2 bytes (`add r8d,-60` vs `sub r8d,60`). New lead: doing the subtraction on the struct field itself (`if (id == 2) tTimeZoneInfo.nBias -= 60; gnTimeZoneBias = -tTimeZoneInfo.nBias;`) DOES give `sub r8d,0x3C`, but the compiler also writes the result back to the address-taken local (`mov [rsp+0x80],r8d`, 8 bytes), which the original lacks. So `sub` comes from a memory read-modify-write being folded into a register; the original likely had the field form with the dead store removed (LTCG/whole-program DSE?). Every register-only form gives `add`: `0 - x`, `--x, x -= 59`, ternary inside the negate, separate `x = x - 60; x = -x`, a one-element array, a small struct copy, a pointer to the local, memcpy into the local, `+= -60`, and RMW on the global itself (all add). Per-branch stores to the global grow the function by 4 bytes.

## 2r-hard01 (claude), 2026-12-21 07:05:20Z

LOGMANAGER_OpenDatedLogFile: 2 bytes off. Everything matches (best source) except at +0x9C: the original subtracts
the daylight hour with `sub r8d,3Ch`, ours emits `add r8d,0FFFFFFC4h` (same length; the opcode's reg field and the
immediate differ). Findings: the time-zone bias is cached in gnTimeZoneBias (0x141D33450, -1 = unset) by an inlined
helper (GetTimeZoneInformation, slot named by this source) and passed as the 3rd argument to 0x140BC83C0, which
returns a 0x28-byte date struct BY VALUE (hidden buffer in rcx), so the copy into *pTime is load-load-load/store x3.
SStrCopy is inlined as `n = len < size-1 ? len : size-1`. LTCG propagated the constant mode "a" and size 0x104.
Tried for the sub: `-=`, `= x - 60`, unsigned, long, int64, a const local, `+= -60`, `0 - x`, `* -1`, a bool flag,
switch, ternaries (bigger), negate-first (reorders), C++17.
