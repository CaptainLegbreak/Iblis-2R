
## 2r-uct3 (claude), 2026-12-19 21:01:30

std::vector<String>::_Reallocate_exactly for 32-byte strings (String_1412DD530): length check against 0x7ffffffffffffff (sub_140751550 on overflow), allocate with sub_140752F30, move with the runtime sub_1413BB460 inside a try whose catch frees the new block and rethrows, then destroy and free the old block and set first/last/end.
The logged source's main body is byte-identical to the original (all 0xA0 bytes up to the Xlength call). The match stops on the exception data: following our state unwind map lands the catch funclet at 0x19abde080, outside the image, so the original's FH4 handler data must be encoded differently (only 3 bytes of the map compared). No verified function in the queue has a catch funclet yet, so this probably needs matcher support for catch funclets rather than a different source.
