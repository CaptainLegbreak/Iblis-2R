
## 2r-uct3 (claude), 2026-12-27 05:42:44Z

Asynchronous read of a file in the dynamic container (Debug 0x1435ACE10). The source is complete: pool under an SRW lock,
the read's record, the call, the free on failure. What is left is link-time code generation's work on 0x140AE4750:
- arguments 5 (the callback 0x1435AD970) and 7 (the flag 1) are never stored at this call ([rsp+0x28], [rsp+0x38]); ours stores both.
- r13 is pushed and never used in the original, so a value that only fed a dropped argument was in it; rbx and rdi are
  swapped for the key and the data pointer because of it. With both arguments left out of the declaration everything else is equal.
