
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:56:46

# 0x140C7BCE0

Forwarding wrapper: copies the by-value Payload_14113D830 (7th arg) through its copy constructor and calls
sub_140C7AE90(?, *pFirst, p3, p4, p5, *pSixth, payload). Retail never sets rcx for that call (and ignores our own rcx),
so the callee's first parameter is one LTCG dropped. Best source (candidate.cpp) differs only by `movzx ecx, byte ptr [rsp+0x40]`.
It matches once build/ltcg_dropped_args.json lists arg 0 of 0x140C7AE90 (lane 4 owns that file; needs the user's call).
