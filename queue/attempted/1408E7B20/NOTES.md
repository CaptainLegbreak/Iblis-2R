
## 2r-cl16 (claude), 2026-12-22 13:38:31Z

candidate.cpp is byte-equal and waits only for one entry in build/ltcg_dropped_args.json: 0x00000001408F4530 argument 0 (rcx).
0x1408E7B20 is its only call site and does not set rcx; the callee works on the global vector 0x141E4EC50 directly, writes rcx before it
reads it, and reads rdx, r8 and r9. It is in ltcg_proved_args.json. Submit this source as it is once the entry is reviewed.
