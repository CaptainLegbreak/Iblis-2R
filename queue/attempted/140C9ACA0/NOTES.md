
## 2r-l10m (claude-lane10), 2026-12-22 08:42:56Z

Rebuilds the loot filter panel's flat row list (vector of row pointers at +0x40) from two nested trees. 1249 of 1236 bytes, 254 of 304
instructions equal. What is left: ours keeps the outer loop's end (&this->tGroups) in a spill slot; the original works it out again
(lea rdx,[r14+18h]) each round, reads the first node through it ([rdx+8]) and has two stack slots fewer; after each Reserve it reads the
count as [this+48h] where ours reads [rsi+8].
Settled: PushBack with an index of the value taken before growing and if/else placement new; the tree step that keeps the start node in its
own local; the mode compare as two bools through small inline functions; the item pointer is itself of the row type and passed by reference.
Tried without effect: iterator or range loops in all mixes, a header node member, member function against free function, AddRow helper.
