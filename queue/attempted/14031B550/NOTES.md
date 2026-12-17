
## 2r-lanes0709-esk (esk), 2026-12-17 09:20:49

Two scratch compiles. Straight common unlink call194/native208; actual nullitemdata special-case call plus goto nonnull continuation produces202. Remaining six bytes: native inventory keptR8, itemdataRCX and callerRCX setup at bothcalls; source prematurely placesinventoryRCX, itemdataRDX and removes corresponding callsetup. Rest of Mode accessor duplicate tests and final condition/calls match structurally, including transformedUnit mode58 only whenkind0/1 andtransform40 nonnull. Real submitted27D6D0 getter used opaquepointer return. No invented calleeclobbers or wrappers. Next lever is real itemdata accessor callboundary/alias model if source evidence appears, not duplicate comparisons.
