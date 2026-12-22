
## 2r-cx7a (claude), 2026-12-22 05:38:09Z

The source is right: 0x1413340D0 with a member at node+0x30 that 0x1413A58A0 destroys. The original never sets rcx for 0x140069FB0's first argument (dropped by link-time code generation); our xor ecx,ecx is stripped by match.py, but it pushes the je at +0x22 past 127 bytes (the original jumps over exactly 127), so ours stays a six-byte jump and is 4 bytes longer. Needs match.py to re-encode a branch after stripping.
