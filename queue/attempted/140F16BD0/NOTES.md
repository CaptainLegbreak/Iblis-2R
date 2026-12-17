
## 2r-mkh0 (esk), 2026-12-16 19:21:06

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

155B/26diff. Two packed4-lane approximation evaluations, first phase-shifted input and then wrapped quarter-shifted input, each polynomial y=(abs(x)*scale+offset)*x, corrected by((abs(y)*y-y)*correction)+y. All operation order, global constant addresses, loads/stores, widths and total length match. Register allocation differs: first input/resultXMM1 vs originalXMM0; second polynomialvalueXMM3 vs originalXMM1.6 compiles: inline helper return vector, expanded two scopes, staged reused vectors, returnvector diagnostic (30diff discarded), commutedfinaladdition unchanged26diff, helper outputpointer unchanged26diff. Retained concise void/helper source. Constants declared as typed rdata globals at their proved relocation addresses; values not read or guessed. Need actual constant/helper types or surrounding SIMD wrapper source to resolve XMM allocation. No arbitrary arithmetic or register-steering constraints.
