
## 2r-lanes0709-esk (esk), 2026-12-17 12:03:39

2 scratch probes both287/293 B. Corrected firstmodel flag offset90→70 after recalculating R11=entry and currentRSP deltaE8: original flag[R11-58]=current90=packet70; initialslot90 remainszero. Currentpacket152B footprint/callargs/zeroextent correct, no byteexactclaim. Native directionindex widenedbyteoffset sharedLEA RCX,RAX*4 and tableRBP; source scaledindexloads with tableR14,6B shorter. Needactual spawnpacket/table accessor source; no padding added.
