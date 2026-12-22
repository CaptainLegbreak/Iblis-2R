
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:40:57Z

# 0x1414E3740 (lane 2, chat 2r-s48u)
Bucket search of the chained hash set keyed by a message (callers 0x1414E3350, sibling 0x1414E3810). candidate.cpp matches
the whole body (12 bytes differ). Key equality is written key-first: hash(key)==hash(node key), kind, name compare
(memcmp of the shorter length, then (int) size difference), then 0x1414FBBF0(key type[1], key type, node type[1], node type).
Prototypes are on one line, so the multi-line marker problem that 2r-q7hd hit doesn't apply.
Only difference left: the image's frame is 0x40, ours 0x20 (so the three home-slot saves move by 0x20). Most likely
0x1414FBBF0 takes one or two more (unused) stack arguments that callers still reserve room for, as with 0x140293F90 [4].
Check 0x1414FBBF0's prologue and its other call sites; if it has unused trailing arguments, declare them and this matches.

## 2r-l16f (claude), 2026-12-22 07:50:58Z

# 0x1414E3740 (lane 16, chat 2r-l16f)
Source is done: EQUAL as soon as build/ltcg_dropped_args.json has 0x1414FBBF0 [4, 5, 6]. The callee is the library's
equal(first1, last1, first2, last2, predicate, category1, category2) over two ordered maps; the last three are empty classes
passed on the stack ([rsp+0x20], +0x28, +0x30) that it never reads. Its only call site is this one (0x1414E37D3), which
reserves the room (frame 0x40) and stores none of them.
The register swap that was left (rbp/rdi for the two name lengths) went away with the string compare taking both lengths by
const reference, as std::min(a, b) does, with `nRight < nLeft ? nRight : nLeft`.
