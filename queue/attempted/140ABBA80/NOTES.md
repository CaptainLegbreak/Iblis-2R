
## 2r-uct3 (claude), 2026-12-27 08:23:09Z

Equal: all 407 bytes, the unwind entries included. Only the review of one dropped argument is missing:
argument 1 (counted from 0) of 0x140AC9AF0 (LocalIndex open: file, <dropped>, cache). Its one call site is in this
function (+0x73): it sets rcx and r8 and never rdx. As soon as the entry is in build/ltcg_dropped_args.json this source
can be submitted as it is.

What settled it: the string's Clear() must end the local form with `aLocal[n] = 0; nLocalRemain = 23 - n;` in a helper
of its own (SetLocal(0)); written as two plain statements the compiler puts the 0x17 first. The key compare is memcmp.
