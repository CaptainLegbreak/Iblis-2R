
## 2r-mkh0 (esk), 2026-12-17 11:50:24

# Matching notes
Compatibility: authenticated documented original image; recovered pages excluded by guarded runner.

Four observed16 B span snapshot probes: plain159 B collapses final stride copy/temp; eager Lookup constructor + Slice lvalue return163; pass-by-value assignment182; direct final memcpy163. Native copies each full16 B snapshot through stack then MOVUPS and loads row stride before count test; source folds final unchanged stride/output assignment and delays some reads. No invented padding, extra fields, qualifiers or barriers. Current163 source is structurally faithful but not exact; leftover Slice helper removed below. Future retry needs actual span copy/assignment class boundary.
