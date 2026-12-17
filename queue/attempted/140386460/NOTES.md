
## 2r-lanes0709-esk (esk), 2026-12-17 03:22:18

Quest UI state callback: output0; flagsbyte46 bits1/0 and47 bits5/6; active11/state13/phase14; specialbranch questIndex2F0 bit5 maps4/3; allreturns true. First boolTest+ifelse maps value with SETNE+ADD3 and173normalized. Separate return after output4 preserves native branches186 vs187. Remaining bit-test helper scheduling/RA: native maskbaseR10 LEA before SHL, offsetRDX>>3/indexRCX&7/dataAL; ours maskRAX LEA after load, offsetRAX/indexRDX/dataCL. Flat bit64, true three-formal quest/state accessor, masked-int/bool, operand swap, staticmask initializer all186normalized and same mechanism. Restored marked externalmask, actual globalname canonical. No arbitrary instructions/flags.
