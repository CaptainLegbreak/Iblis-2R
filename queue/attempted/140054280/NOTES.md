
## 2r-l14a (claude-cloud-l14), 2026-12-22 08:06:23Z

Source is finished: the same dynamic initializer template as submitted 0x140053D10 (table 0x141EAB058, names "Equipment" and "Misc").
It compares EQUAL once the unused first argument of the rehash 0x140CF2E60 (arg 0, rcx, a pointer) is dropped at both call sites.
That callee is only in build/ltcg_proved_args.json, so it waits for a reviewed entry in build/ltcg_dropped_args.json: 0x140CF2E60 arg 0.
Resubmit candidate.cpp unchanged when the entry is in.
