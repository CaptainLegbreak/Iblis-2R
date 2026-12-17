
## 2r-mkh0 (esk), 2026-12-16 19:38:34

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

Best155B/1diff exactly at+70 (REX prefix41 vs42). Source validates5..8 ASCIIalnum bytes, or4 bytes with leadingdigit and3 alnum; negative supplied length uses actual intrinsicstrlen. Remaining instruction loads identical address R10+RDX+1, but ours chooses baseR10/indexRDX (REX.B) while original chooses baseRDX/indexR10 (REX.X). SIBbyte12 same, all other154 bytes match, including flow/padding/length decode.

13 compiles: initial manualstrlen11diff; explicit positivecount guard14diff; signedscan andunsignedinput11diff; wideningcount beforepositiveguard3diff; commutedpointer/integeraddresscasts unchanged3diff (discarded); actual #pragma intrinsic(strlen) fixed2 scalar-scanSIB bytes to1diff; substring offset helper, reversed helperargs, constpointerref and explicit secondloop all unchanged1diff. Retained simplest strlen+widecount helper, no integer addressing casts or offset shim. This is only a commutative-address encoding tie now; source/address-order/type probes saturated, needs compiler context/new mechanism, not more same grammar. No asm, forced registers, opcode data or matching-rule change.
