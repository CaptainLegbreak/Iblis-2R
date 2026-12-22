
## 2r-8hy5 (claude), 2026-12-22 10:00:02Z

# 0x14087CD60 (EnTT storage of 0x58-byte inline strings: emplace an empty one for an entity)

candidate.cpp: the pool view of 0x140909A50 (values vector at 0x38, delegates at 0x50), the value type Inner_14051EDB0
(the 64-byte-buffer string of 0x140575EA0) with an inline default constructor; `tValues.EmplaceBack(Inner())` (move
construct at the end with 0x14051EDB0, else 0x1408BF550, the reallocating emplace), then the temp's destructor, the
sparse insert 0x1405394F0, the delegates and the return through the pages. Every instruction and block matches;
16 bytes differ, all register choice: the original keeps the pool in rbp and the registry in r14 (r15 pushed and never
used), ours the pool in r14 and the registry in r15 (rbp pushed and never used). The unused pushed register suggests
the original's emplace inlined more (the real std::vector emplace_back) that was then removed.
Not this: /EHsc (adds the ip2state nops; the original has none), a free function, inlining the emplace by hand (279),
a named local moved in (290).
