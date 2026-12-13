
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:19:01

# 0x141086FF0

Matches except for one argument: the original never sets stack argument 7 ([rsp+0x38]) for the call to
sub_141088230, which means LTCG dropped that unused parameter of 0x141088230. Ours passes an empty tag there and
copies one byte (122 vs 110). The rest of the body (two cursors over one zeroed counter, counts from pRange->nCount,
pass-through of rcx/rdx/r8/r9 and the two stack arguments) is byte-identical.

Unblock: add arg 7 of 0x0000000141088230 to build/ltcg_dropped_args.json (lane 4 owns that file; needs the user's
yes). Then candidate.cpp here should match as written.
