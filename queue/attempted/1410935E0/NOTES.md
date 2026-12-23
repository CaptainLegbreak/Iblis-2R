
## 2r-cx7a (claude), 2026-12-23 00:41:31Z

455 of 457 bytes, one idiom left: n1C = (nTopology == 1) ? -1 : 0 is mov eax,-1 / cmp [r10],1 / cmove r9d,eax in the original (r9d is the shared zero), ours is setne r9b / dec r9d, and n24 = 0 is then stored earlier. Tried if, switch, both orders, pointers to the two values, float zero, vanishing loops, a table (4.5 but longer), home alias. The volatile reads of dwFlags before the 0x10 and 0x20 tests stand for the reloads the original has there.
