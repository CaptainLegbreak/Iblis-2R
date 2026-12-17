
## 2r-lanes0709-esk (esk), 2026-12-17 10:46:27

Two scratchcompiles172→174B/native174. Correct unsignedUnitGUID/ownerIDslot view (actualcallee storesunchangedR9D) with~0U sentinelrecovers nativeMOVR9DFFFFFFFF ratherthanLEAfromECX4, adding2B. Remaining9bytes allID/list NVroles swapped: sourceincomingID ESI andallocatedlistRDI; originalID EDI/listRSI withcorrespondingpush/save/restore/move operands. Everyotheroperation andunsignedratioDIV exactlysame. Actual078690record0xD4 denominator3C/numerator3D; allocateStatList4/0/defaulttype6 always, attachonlydenominatornonzero. No fabricatedcalleecontract, narrowing, unusedoperations orpadding. Best174B/9diffsource retained.
