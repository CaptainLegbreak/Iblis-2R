
## 2r-8osc (claude), 2026-12-23 21:11:45Z

Play. Needs an entry in ltcg_dropped_args.json for 0x140D8ECF0 (FMOD's playSound: channel and paused, arguments 1 and 3, are set at no call and not read; requested).
With it the setups go away, but the inlined system check still uses r10 for the system where the original uses r9. One more: the entry in rax, original rcx.
