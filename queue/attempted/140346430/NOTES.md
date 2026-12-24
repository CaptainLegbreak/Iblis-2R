
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

Best source: 132 instructions differ; noalias on 0x140321300 and 0x14033CA80 gives the right frame.
- Left: the image keeps nBodyLoc in esi and reads both item ids from memory; ours keeps the ids in ebx/esi and spills nBodyLoc. Everything else follows from that.
- An asmclimb run brought the instruction score from 161 to 121 with `Hold`-like steps, nothing equal. `Packet aPackets[1]` (which solved 0x1403469B0) changes nothing here.
