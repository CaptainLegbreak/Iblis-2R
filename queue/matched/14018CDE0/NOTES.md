# 0x14018CDE0

Validation check: returns the error of 0x14024AB50 if any; when the global gate g_141DCF25F is set, returns 9 if 0x1400D3980 rejects the record id (0 without a holder); then returns 9 if the state is zero and the record has a kind byte (0x112) with flag 0x10 at 0x29 that 0x1400F5B00 scores <= 0; else 0. Names are placeholders.

- 0x1400BD800 is called with no argument: the original sets no rcx (differs from the tree prototype, marked).
- The id ternary must be written `!pHolder ? 0 : id` for the original branch order.
