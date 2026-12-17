
## 2r-lanes0709-esk (esk), 2026-12-16 18:07:54

Compiler-generated virtual-base scalar deleting destructor. Incoming subobject pointer minus0x18 iscomplete head; vbtable pointers at head0 andhead0x10, signed offsets atvbtable+4. Four vptr writes to17320B8/1732110/1732030/17320E0, then flagbit1 allocatorfree. Explicit source model labelled non-original is141 vs147 B: MSVC removes null-head test after vbtable dereferences and uses headrbx rather than originalsubobjectrcx-relative writes. Routing through real inline operator delete does not restore generated nullcheck. Need genuine class hierarchy/vbtable declarations, not artificial volatile/opaque-pointer barriers; no exact hit.
