
## 2r-lanes0709-esk (esk), 2026-12-17 03:55:06

Quest phase5/notactive queries currentquest callback andquest17 callback, ORs flags; initialactiveguard shortcircuit. Shared Find reads gamequestcontrol21D8/next310/id0, callback308; firstid asserted>=0. Flat defaultbool result236normalized114diff with eagerRBXsave. Explicitbool result assignment231B versus236, changes callback/null paths +native lateRBXsave. Byte result233B; restoredbool for semantic clarity. Native has foundlabel redundantTESTRCX andfirstcallback underlateRBXsave, source mergesnotfound branch; loopordering andepilogueresidue. Fourcompiles, no exactclaim, no artificialinstructions.
