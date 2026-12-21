
## 2r-7a4c (claude), 2026-12-21 05:01:11Z

# 0x140EF1930 near-miss (258 vs 256): slot-pool acquire

Hidden-return member function (this unused): walks a chain of 4-slot pools (pool layout as matched
140EF1A30: next +0, CRITICAL_SECTION +8, free count +0x30, free-index bytes +0x34, 0x78-byte slots +0x38),
popping a free index under the pool's lock; the sentinel int at 0x141D38140 means none. With none left it
allocates a new pool (hook 0x141DE7268 or sub_1407E2F70: 0x218 bytes, align 0x80), constructs it with
sub_140EF1A30, links it after the first pool and pops from it. Returns a counted reference (lock inc of the
slot's +8) or null.

candidate.cpp (one loop, shared exit) matches the control flow and every instruction except: the original
keeps the pool in rsi and the index in edi, and uses rdi directly in `imul rcx,rdi,0x78`; ours keeps the pool
in rbx and the index in esi and adds a `mov eax,esi` zero-extension (2 bytes).

Tried: 64-bit index in the caller, 64-bit or byte index inside Pop. 0x140EFEAF0 is the same template
(pool 0x3C0 bytes, 0x70-byte slots at +0x40, constructor 0x140EFEBF0) and will need the same fix.
