
## 2r-mkh0 (esk), 2026-12-17 11:03:02

# Matching notes
Compatibility: authenticated documented original image; 105 recovered pages excluded by fail-closed runner.

Best 170 B, nine differing operand bytes: source cursor RDX / destination RCX versus native source RCX / destination RDX; all other code and free/capacity ownership are exact. Native 16-byte element copy and capacity-growth callee are corroborated by verified 086020. Six bounded source probes: direct placement construction 170/9; std::uninitialized_copy 143 (memmove lowering); plain assignment loop identical170/9; nontrivial element copy constructor177; postincrement placement172; ordinary inline CopyRange returning iterator167. Restored direct typed copy source. No qualifiers/barriers/padding or fabricated callee clobbers used. Future retry needs a real copy-iterator source boundary, not arithmetic spelling.
