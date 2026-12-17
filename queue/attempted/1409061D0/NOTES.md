
## 2r-mkh0 (esk), 2026-12-16 19:05:38

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

158/155 bytes. Spin waits on volatile state pointer at20 then state byteC8 until4; computes two output blocks using source310/5D0, or copies first into second when flag38 is clear. First call setup exact and all frame/register roles agree. Sole extra instruction at+73 is MOV RCX,RDI before second905E20 call: original leavesRCX containing the spin-loop status4, proving that callee first argument is unused afterLTCG. Existing normalizer has no such entry. Natural declared first argument uses output object, not arbitrary spin-state integer; no verifier/normalizer changes or false source parameter introduced. One compile confirms isolated known blocker; rotate pending real callee signature/body or owner-supported LTCG dropped-arg rule.
