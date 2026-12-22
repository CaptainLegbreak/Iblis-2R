
## 2r-n5kt (claude), 2026-12-22 23:09:51Z

Same instructions, one register apart: the image reuses xmm0 for the element's 0.0 (movss 1.0; store; xorps xmm0,xmm0;
store), ours puts the zero in xmm1. The element is { hash 0x811C9DC5, 1.0f, hash 0x811C9DC5, 0.0f }.
Tried without effect: plain members, default member values, a pair struct with and without constructors (values, const
references, assignment in the body), arrays, wrappers around the float or the hash, both orders. Needs the verified body of
0x1405BB800 in the unit, which the source has.
