
## 2r-lanes0709-esk (esk), 2026-12-18 19:17:20

Anchored SrvHit24 PantherOrange identity corroborated full primary1592 and supported unpaired45C070. All ordinary direct dependencies known; no protected/network body work. Two probes: first signed ClassId798/native797; low32 unsigned return (same null -1 bits, labelled) removes LEA and restores native MOV default, gives800/native797. Read-only full target instruction LCS PROVES sole operational difference: extra MOV RDX,RBX owner argument for full five-formal FillDamage3EFEE0, plus game RCX setup scheduled before/after it. Every other instruction operand/size aligns (calls/jumps/RIP displacement treated symbolically).

Full primary FillDamage MissMode.cpp788–888 does not use pOwner, and supported45C070 declares/calls all five args. Keep full real ABI. NO call-slot omission/dropmap/tools changes; not EQUAL, not submitted. Source packet retained for legitimate callee-first source audit/owner normalizer review; same exact gate as peer Hit22. No speculative private helper/body/clobber.

## 2r-l39k (claude), 2026-12-24 03:24:31Z

# 0x1403F7BD0

- Equal but for one pair: after the dropped argument 1 of 0x1403EFEE0 (in the reviewed table) is taken out, `mov rcx, <game>` and the store
  of the last zero qword of the damage callback stand the other way round. The setup we still schedule sits between them; the value
  passed, the position getters' place and four ways to write the zero fill (216 variants) change nothing.
- lane24-left-out does not help as it is: it refuses a callee that also takes an argument on the stack ("takes a later argument on the
  stack"). The same limit stops 0x1403FB380, 0x1403FC9C0 (0x1404156A0) and 0x1403F1DF0 (0x1403F1C10).
