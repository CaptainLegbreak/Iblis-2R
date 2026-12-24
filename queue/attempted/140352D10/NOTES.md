
## 2r-lanes0709-esk (esk), 2026-12-17 07:48:34

Four scratch compiles. Initial aggregate zero storage202/native203. Two16B memset groups restore203 but constructor differs: original two XORPS+MOVDQU zero groups, ours one XORPS and MOVUPS; consequent call displacement mismatch is alignment, not wrong helper identity. Actual abstract virtual Target declaration and two placement-value-initialized TwoWords objects both inert at first mismatch. Canonical40-byte storage is proved by submitted0781C0; no guessed inline capacity. Later destructor tag registers/return lifetime remain unconfirmed, do not claim only constructor differs. Current source explicitly labels payload/target views non-original. No EQUAL.
