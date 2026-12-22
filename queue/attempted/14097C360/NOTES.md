
## 2r-cl07 (claude), 2026-12-22 10:02:05Z

# 0x14097C360
Copies a 0x140-byte record out of a global map under the SRW lock 0x141E52520: key = this->+8, entry =
0x14099F8E0(&key) (the map lookup; returns the record), *destination(*arg2) = *entry.
Not written: the image calls 0x14099F8E0 right after AcquireSRWLockExclusive without setting rcx. LTCG propagated
the map's address (a global; the callee loads it itself, `mov r10, [rip+...]`) and dropped argument 0. Both direct
call sites (0x14097120F, 0x14097C388) leave rcx unset. It needs a build/ltcg_dropped_args.json entry for argument
0 of 0x14099F8E0; then this is a short function (lock, lookup, struct copy, unlock -- the copy runs after the
unlock in the image).
