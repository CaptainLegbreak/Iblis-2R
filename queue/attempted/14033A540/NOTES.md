
## 2r-lanes0709-esk (esk), 2026-12-16 23:58:34

Native availability check then monster owner query. Dead type0 mode0/17,type1 mode0/12,other flags2 bit26; flags bit16 rejects. Owner data10->38->game60/id68/type6C calls3772D0. Natural inline helpers146B vs177: folds duplicate type checks and merges null returns. Labelled _ReadWriteBarrier between helpers153B retains duplicate memory type read instead of native cached R9D; switch Dead154B. Native keeps duplicate CMP R9D,1 on non0/1 path and separate null-owner epilogues. No true source for this late-inline boundary yet. 4 compiles. No flags modified.
