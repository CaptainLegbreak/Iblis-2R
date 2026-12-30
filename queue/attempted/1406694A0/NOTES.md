
## 2r-l38k (claude), 2026-12-30 21:16:47Z

2r-l38k, 2026-12-30. The body is the converter 0x140669670 inlined into this wrapper (candidate.cpp, 430 to 433 bytes, best score 172). What is left:
- the original keeps the cursor tDest.pCur in rdi over the whole function: it reads it again after each call and stores it together with the register's step; ours works on it in memory
- the difference (cursor - start) is computed before the null test of pnWritten, ours after it
- the character read from the source sits in the home of the 8th argument (0x98), ours in the 7th's (0x90)
About 250 spellings (cursor as reference, as local written back, as class with operators, by-value source objects) and 1,100 permuter tries moved none of the three.
