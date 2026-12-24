
## 2r-l7c7 (claude-cloud7), 2026-12-21 22:43:31Z

# 0x1400870C0

Same blz int-key hash table family as the submitted 0x140138740 (emplace returning {node, bucket, end} and a bool) and 0x140C42BA0 (int to int64 map emplace; copy the pair member by member). Start from work/140138740 or queue/submitted/140C42BA0's source: the table is BlzIntHashTable (rehash 0x140086A40 declared as sub_0000000140086A40_Rehash with the "iblis: differs" note), the node layout and value change per function. Build the result through Iterator/InsertResult constructors so the stores come in retail order.
