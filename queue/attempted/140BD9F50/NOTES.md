
## 2r-c104 (claude), 2026-12-21 21:56:44Z

# 0x140BD9F50 (rows for the presence entries of a client service, looked up by type id)

Best: candidate.cpp (220 of 225 instructions, 884 vs 880 bytes). The logic is complete: murmur-hash lookup of the
service (+0x38 bucket count, +0x40 buckets, node {next, key, value}), a callable {service, &list} invoked on
[service+0x390] under the SRW lock at +0x398, then one row (0x68 bytes) per 0x60-byte entry, then the list's teardown.
Shapes that matter: the callable as a temporary bound to `&&` (by value makes a second copy, also under C++17); the
closure stored before the vtable word; `<new>`'s placement new (no null check); First()/Second() called again for
each use, so the default-instance test repeats; 1-or-2 from FullName().IsEmpty().
Left, each independent:
1. Frame 0xC8 vs 0xA8: the original does not let the per-entry id message (rbp-0x31) share a slot with the callable
   (rbp-0x11). Declaring one more id message in the outer scope gives exactly this frame.
2. The id message: original zeroes the has-bits qword, then the metadata, sets has-bits = 1 *before* the
   default-instance test and stores the value after the 64-bit id has been read (so [g_141D20A28+0x20] is loaded once).
   `|= 1` before the test folds with the zero store here; SetId() puts it in both arms.
3. Loop bias: rsi = entry+0x20 in the original, entry+0x18 here.
4. Lookup: original loads the bucket count before the last hash rounds (rcx) and does not rotate the chain loop
   (cmp; je; next; jmp).
