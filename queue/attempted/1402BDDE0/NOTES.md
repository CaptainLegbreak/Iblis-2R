
## 2r-lanes0709-esk (esk), 2026-12-17 02:45:34

Six compiles including one syntax failure in an AssignRange draft. Closest295 B25diff: flat and member-wrapper assignment models same body; actual member entry also same25; separate deep-copy range helper295 B65diff discarded. Restored closest wrapper-model. Native selfRSI/endRDI versus source selfRDI/endRSI propagates25 operand bytes. Owned source transfers pointer/count/cap and empties it; borrowed source deep-copies/reuses borrowed destination as original conditional requires. Labelled whole tagged-capacity assignment preserves newly allocated ownership.
