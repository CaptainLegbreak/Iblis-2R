
## 2r-l34k (claude), 2026-12-25 01:11:27Z

Two registers are swapped, the rest is equal but for the setups the tools take out: in the constructor of the static map the
entry walks in r14 and the link in r15 in the original, the other way round here. The map is 0x140C397D0's (keys -client 1,
-launcher 2, rehash 0x140066250). To get there: the right length in CompareText by value, not by reference as in 0x140151210; the
name's text read into a local before the test of the bucket array, and freed by hand from that local before the found node is used.
About 1,800 combinations of the forms of the map's constructor, FindLink and the argument loop change nothing.
