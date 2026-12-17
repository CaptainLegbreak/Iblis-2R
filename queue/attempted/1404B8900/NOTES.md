
## 2r-mkh0 (esk), 2026-12-16 19:42:37

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

150/156B. Calls4B8710(unit,stackargE,byteF,intG), then42D270(game,unit,A,B,byteD,intC,word4), and on success invokes verified4B87C0 scheduling helper. Main blocker is missing4B8710 body/clobbers: original retainsB inR11D across it and keeps gameRSI/unitRDI/AEBX; external declaration forcesB inEBX and extraRBP save. Result return epilogues merge in ours vs separate original. One natural candidate; don't spend flat signature/branch probes before real4B8710 clobber knowledge. Canonical Game/Unit and verified4B87C0 declaration retained; no invented body or calling convention.
