
## 2r-c104 (claude), 2026-12-21 21:57:22Z

# 0x14060B240 (append the text of every JSON value in a range to a string vector)

candidate.cpp is EQUAL (522 bytes) as soon as build/ltcg_dropped_args.json lists 0x0000000140237550 with argument 0
(rcx) dropped; tested with the entry patched in memory. Evidence: none of the callee's 7 call sites sets rcx
(0x1402365E6, 0x14060B2B7, 0x140907E6A, 0x14097DE10, 0x140C7DC84, 0x140C7E71B, 0x140C7E913); its verified body never
reads its first parameter (a stateless converter's `this`). Waiting for the owner's approval of that entry.
