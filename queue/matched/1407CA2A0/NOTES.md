# 0x1407CA2A0 (lane 4, 2r-l4k9)

EnTT basic_any manager for a small value held in place, the same family as the verified 0x140856820/0x1407CA880 (generator idea: copy 0/1, compare 3, address 4/5, reference managers 6/7, type info 8). This one inlines the type index (a function-local static taken from the counter g_141E7D6F4) into case 8.

best.cpp evaluates the index into a local before building the info, so the order matches, and the matcher's PGO pass folds the thread-local index and moves the static initialiser inline. What remains is the length (140855DA0: 303 vs 304; 1407CA2A0: 307 vs 304); in 140855DA0 the instructions agree and the byte looks like the padding before the jump table after the PGO move removes our jmp. No verified manager with an inline index exists yet to compare with.
