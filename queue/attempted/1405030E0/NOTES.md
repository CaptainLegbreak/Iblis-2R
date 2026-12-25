
## 2r-l38k (claude), 2026-12-25 04:43:44Z

1 byte off when compiled without argument 4 of 0x1404EB430 (match.py says so itself): `mov ecx, [rdx+rcx]` for the original's `[rcx+rdx]`, the second look at the sparse page in TryGet of pool 0x14051E340.
0x1404AEBD0 doesn't read its first argument; rcx still holds the visitor there, so I pass that (its value isn't known).
Tried without effect: 40 forms of Index(), 100 forms of the loop, TryGet and Contains, EnTT's own pool, a std::vector pool as in 0x1405865E0 (whose two loads do differ this way), a deletable loop at 9 places, a 280 s walker.
