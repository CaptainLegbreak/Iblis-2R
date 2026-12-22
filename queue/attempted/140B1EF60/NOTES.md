
## 2r-7a4c (claude), 2026-12-22 07:34:29Z

# 140B1EF60 — worker singleton (static local at 0x142091D40, guard 0x142091D20)

Members: 0x1400-byte buffer, SRWLOCK at +0x1400, thread record at +0x1408 (BC7200's callback type),
an event at +0x1420 (CreateEventA, asserts when it fails), SRWLOCK at +0x1428, int at +0x1430,
a list head at +0x1438 (next = self, prev = self|1). The ctor body calls 140B1F090(this), starts the
thread at 140B1DF50 through 140BC7200, then calls an unnamed import as (thread handle, 1). I named
that import SetThreadPriority (THREAD_PRIORITY_ABOVE_NORMAL); it's unconfirmed. atexit(1415BE2E0).

Status: under the PGO layout, 288 vs 293. What's left:
- the original puts the CreateEventA-failed assert out of line at the end; ours is inline after `jne`;
- the original does the three thread-field stores before CreateEventA's argument setup (ours interleaves,
  even with volatile stores);
- `call; nop` after the import and after atexit in the original (EH state boundaries?), none in ours;
- `lea edx,[rbx+1]` vs ours `mov edx,1`.
Tried: volatile stores, a declared destructor with the compiler's own atexit.
