
## 2r-uct3 (claude), 2026-12-12 22:25:35

Clears a thread_local byte (TLS offset 0x138), calls slot 0x1415DC578 with &obj->x10, then tail-jumps through slot 0x1415DCA18 (the release half of the SRW lock pair) with &obj->x8. Shape suggests a condition-variable wake (slot 0x1415DC578, unconfirmed) followed by the unlock; I did not name either slot.
Two blockers: the original reads the TLS array at index 0 directly (no _tls_index load, an executable-wide optimization), and the TLS offset is a SECREL relocation, which match.py cannot compare yet. Park until SECREL support lands.

## 2r-t08m (claude), 2026-12-16 14:15:12

# 0x0000000140B30F50

Two findings updating the earlier attempt:

1. Call order: the first call (`+0x22`) is `ReleaseSRWLockExclusive` (`0x1415DCA18`) on `&pWaiter->pLock` (`+0x10`), and the tail jump (`+0x31`) is the unnamed import slot `0x1415DC578` on `&pWaiter->pCondition` (`+0x08`). Slot `0x1415DC578` sits between `TryAcquireSRWLockExclusive` (`0x1415DC550`) and `InitializeConditionVariable` (`0x1415DC588`), so it is likely `WakeConditionVariable` or `WakeAllConditionVariable`, but this function alone cannot distinguish the two with 100% certainty.
2. TLS scheduling diff with PGO `_tls_index` folding: `match.py`'s PGO pass now folds `_tls_index` to 0 and compares the SECREL store, leaving only 14 differing bytes starting at `+0x06`: our `/c` build emits `mov rbx, rcx` before `mov rax, gs:[0x58]` (because `ecx` is needed for `_tls_index` before PGO removes it), whereas the original LTCG build schedules `mov rax, gs:[0x58]` before `mov rbx, rcx`.

Tried: `thread_local bool`, `__declspec(thread) bool`, `static thread_local`, `volatile`, member function, inline helper, `// iblis: std:c++17`, padded TLS struct (+4 B), `extern __declspec(thread)` (adds TLS init guard). All plain TLS definitions hit the exact same 14-byte schedule diff at `+0x06`.
