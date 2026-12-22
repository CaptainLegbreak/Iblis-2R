
## 2r-m2zg (claude), 2026-12-22 11:47:34Z

# 0x140650700

Only the order of two instructions is left: `mov ecx, <offset of _Init_thread_epoch>` and `mov rbx, rdx` around the guard's TLS read,
the scheduler after LTCG folded `_tls_index`. `tools/tlssched.py` handles that order only when the run itself holds the `gs:[58h]` read or
the epoch read; here the two instructions stand between them. With that condition widened to a run that holds the load of the epoch's
offset, the bytes are equal (checked in a scratch run, 519 bytes). Waits for the owner. Same shape: 0x140650910.

What fixed the rest: the job's vtable store goes in after the whole 0x48-byte copy with `std::launder(this)->pVtbl = ...` in the constructor.
