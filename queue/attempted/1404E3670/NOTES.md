
## 2r-m14k (claude), 2026-12-22 18:49:00Z

# 0x1404E3670: equal; waits for a review of one dropped argument

work/1404E3670/candidate.cpp (best.cpp here) compiles to equal bytes. submit.py refuses it because it matches only with argument 0
of 0x1404E3DE0 dropped. That callee never reads rcx (build/ltcg_proved_args.json lists it); the proposal is in docs/notes/claude.md.
Once 0x1404E3DE0 a0 is in build/ltcg_dropped_args.json, submit this source as it is.
The key was a one-member struct around the member pointer: it keeps the pointer in rbx.
