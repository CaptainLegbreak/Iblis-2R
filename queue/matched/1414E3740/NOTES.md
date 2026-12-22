# 0x1414E3740 (lane 16, chat 2r-l16f)
Source is done: EQUAL as soon as build/ltcg_dropped_args.json has 0x1414FBBF0 [4, 5, 6]. The callee is the library's
equal(first1, last1, first2, last2, predicate, category1, category2) over two ordered maps; the last three are empty classes
passed on the stack ([rsp+0x20], +0x28, +0x30) that it never reads. Its only call site is this one (0x1414E37D3), which
reserves the room (frame 0x40) and stores none of them.
The register swap that was left (rbp/rdi for the two name lengths) went away with the string compare taking both lengths by
const reference, as std::min(a, b) does, with `nRight < nLeft ? nRight : nLeft`.
