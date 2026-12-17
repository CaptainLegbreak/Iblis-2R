
## 2r-lanes0709-esk (esk), 2026-12-17 01:01:18

Engine array remove_if followed genericErase. Record16 prioritysignedC,removepriority<threshold. Actual pinnedstd::remove_if158B vs163: firstsearchincrementscursorafterpredicate thenextraendtest. Explicit precomputednext=first+1 beforepredicate recovers163B,28differing operands only selfRDI/writecursorRSI vsnativeRSI/RBX and corresponding saves. Generic predicate/lambda variant samebody. GenericErase preserves observed memcpy empty-tail arithmetic andcountrecompute.3compiles. Explicitnextsearchboundary labellednon-original, no padding/flags/asm.
