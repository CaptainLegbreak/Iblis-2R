
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:58:07Z

# 0x140E363B0 (lane 2, 2r-s48u)
Fills a descriptor from a parameter block (type 0x105/0x106/0x107/0x102 and header size 0x10/0x18/0x10/0xC from
the flags at +0x6C and +0x70; pitch = (width + 0x147) & ~7; the rest copied). Everything after the branch matches.
Difference: the original stores the type in each branch (immediates in the second and third, and
`lea r9d,[rax+0x10]` reusing the zero flag); ours sinks the three type stores into one store at the join.
Tried a switch for the second branch and storing the size in terms of the flag.
