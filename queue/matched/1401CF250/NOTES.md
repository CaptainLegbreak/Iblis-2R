# 0x1401CF250

Validation check: returns the error of 0x140291BA0 if any; when the global gate g_141EBE4B7 is set, returns 9 if 0x1400EB3A0 rejects the record id (0 without a holder); then returns 9 if the state is zero and the record has a kind byte (0x112) with flag 0x10 at 0x29 that 0x140115E50 scores <= 0; else 0. Names are placeholders.

- 0x1400D4F90 is called with no argument: the original sets no rcx (differs from the tree prototype, marked).
- The id ternary must be written `!pHolder ? 0 : id` for the original branch order.
