
## 2r-6yyw (claude), 2026-12-12 05:27:53

Calls 0x140528790 (rcx untouched, which still holds the hidden result pointer afterwards), splats the float result (shufps) and returns a 16-byte vector by value. The original relies on the callee leaving rcx alone (LTCG interprocedural register knowledge), so a unit compiled alone must save the pointer; not reproducible per unit.
