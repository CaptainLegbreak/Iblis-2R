
## 2r-n5kt (claude), 2026-12-23 00:19:48Z

# 0x140950560 (2r-n5kt, 2026-12-23): 4 bytes left
Same size and instructions. In both loops that read a list of transforms the image forms the address of the entry as
`add rcx, rax; mov [rsp+x], rcx`; ours is `add rax, rcx; mov [rsp+x], rax` (+0x181 and +0x36D).
What gave the register layout: a one-line helper that takes the JSON object by value (ReadTransform2). Calling
0x140594xxx's reader directly gives the right `add`, but swaps rbx, r14 and r15 for the whole loop.
Tried: about 40 forms of the list and object wrappers, operator[] in all spellings, the helper's parameters by value,
reference and pointer, and 7 minutes of contrib/permute/walk.py with 4 chains (never below 4).
Map insert after 0x1409B2EE0, with 0x1400B0EC0's body in the unit (its registers are used across the call).
