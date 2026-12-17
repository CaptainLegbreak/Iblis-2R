
## 2r-lanes0709-esk (esk), 2026-12-17 13:06:41

Two baseline probes C++14/17 identical. Raw185 normalized178/native178; exactly2 operand bytes differ: native MOVD XMM0,EDI;CVTDQ2PS XMM0,XMM0;MOVSS [RBX+24],XMM0; ours conversion output XMM1, input XMM0, final storeXMM1. All other bytes/event scheduling/assert/epilogue exact. Uses real intrinsics and observed integer-to-float semantics; no invented arithmetic or additional loads. C++17 inert. Rotate for genuine SIMD wrapper/source boundary, not broad spellings.
