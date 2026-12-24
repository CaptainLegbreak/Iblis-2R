# 0x14106A310 (vector of protobuf messages built from a {data, count} span) — chat 2r-cz7q

Settled (best.cpp): zero the three words, n = (first + count - first) / 40 (signed, magic 0x6666666666666667),
allocate n*40 align 16 through 0x140B3AC60's slot 1 read into a function pointer, store data and the capacity
word (n with the not-owned bit clear), copy-construct each message (vtable 0x1416DF278, four zeroed words, then
MergeFrom 0x14110FD20), size = n. Same instructions as the original up to the copy loop.
Left: ours addresses the loop's destination through a pointer biased by +0x10 (`lea rbx,[rax+0x10]`, stores at
[rbx-0x10]..[rbx+0x10]) and saves rbx lazily; the original keeps the plain pointer in rbx (saved at entry) and copies
it with `mov rbx,rax` before storing pData. Tried: default ctor + MergeFrom call vs a copy constructor, a Copy helper,
pData/capacity store order, while(pDest++) and a destination-end loop (larger).
