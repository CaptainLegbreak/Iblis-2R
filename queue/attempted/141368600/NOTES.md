# 0x141368600 string array from a range: best.cpp compiles EQUAL (222 bytes)

best.cpp matched in scratch after it was handed back (the chat that found it can't claim it again). Two things
make it equal: assign the allocation through `pDest = pThis->pData = Allocate(...)`, and walk the copy with a
separate output pointer, `for (String* pOut = pDest; pFirst != pLast; ++pOut, ++pFirst)`, so the compiler keeps the
source and destination as two pointers. The same shape matched 0x140CBDCA0. Copy best.cpp to candidate.cpp, run
match.py and consistency.py, then submit.
