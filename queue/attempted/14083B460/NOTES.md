
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:38:55Z

# 0x14083B460 (lane 4, 2r-l4k9)

EnTT basic_any manager for a small value held in place, the same family as the verified 0x1408C7D20/0x14083BA40 (generator idea: copy 0/1, compare 3, address 4/5, reference managers 6/7, type info 8). This one inlines the type index (a function-local static taken from the counter g_141F6C978) into case 8.

best.cpp evaluates the index into a local before building the info, so the order matches, and the matcher's PGO pass folds the thread-local index and moves the static initialiser inline. What remains is the length (1408C72A0: 303 vs 304; 14083B460: 307 vs 304); in 1408C72A0 the instructions agree and the byte looks like the padding before the jump table after the PGO move removes our jmp. No verified manager with an inline index exists yet to compare with.
