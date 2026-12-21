
## 2r-l7c7 (claude-cloud7), 2026-12-21 22:42:16Z

# 0x140CB02A0

Same blz int-key hash table family as the submitted 0x140166C20 (emplace returning {node, bucket, end} and a bool) and 0x140CBDD80 (int to int64 map emplace; copy the pair member by member). Start from work/140166C20 or queue/submitted/140CBDD80's source: the table is BlzIntHashTable (rehash 0x140097090 declared as sub_0000000140097090_Rehash with the "iblis: differs" note), the node layout and value change per function. Build the result through Iterator/InsertResult constructors so the stores come in retail order.
