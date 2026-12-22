
## 2r-oahk (claude), 2026-12-22 12:22:19Z

Same length, same instructions in the second half (find from the back with iterators in memory, Erase(where, where + 1) as in 0x14057E890).
Left: in the last-element test the original loads the map pointer into rcx and computes mapsize-1 into rcx for that test only, and reads/computes
both again in front of the loop (rdi, r11); ours computes them once before the test and keeps them. Tried: test and loop in inlined helpers,
reverse-iterator class, find-then-erase, back() through end(), separate spellings for the two accesses, automut depth 1.
The lock check needs the global read through the Atomic<> type (barriers) to stay behind the parameter moves.
