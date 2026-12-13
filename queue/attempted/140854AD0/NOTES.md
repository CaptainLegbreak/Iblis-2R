
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:29:35

# Notes

Make form, non-const source = bound: Payload_1402A5050 moved (ctor 0x1402A5050) @0, int @0xB8, weak obj/rep @0xC0/0xC8 (lock template from 140854A20), int @0xD0, owned ptr @0xD8 moved (copy then null the source).
candidate.cpp is 1 byte long: register swap only. Retail keeps the shared zero in r8 and the rep in rdx; ours puts zero in edx and rep in r8 (r8 needs a REX prefix on the test). Tried: chained rep assignment, temp for the owned pointer, nullptr vs 0. Not tried: different struct nesting for the tail int + owned pointer (e.g. a unique_ptr-style member with its own move).
