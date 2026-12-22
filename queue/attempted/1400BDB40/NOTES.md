
## 2r-8hy5 (claude), 2026-12-22 08:15:28Z

# 1400BDB40 — create an item unit from an item packet

Shape (scripts: 0bdb40.py, best 290 vs 278): (version, packet, parsed info or null, x, y). If no info:
sub_140279650(version, packet+8, size-8, 0, &local info, 0x69). act = sub_14027DC70(version, 4);
item = act ? sub_14006F640(act, packet->unitId, info->classId, x, y, 4, info->byte8, false) : 0;
sub_140279890(item, packet+8, size-8, 0, <slot 5 never written in the image>, 0x69, &error);
if error: sub_14006EE70(packet->unitId, 4) (passed as `mov edx,4`), return 0; else item. GS from the info local.
Remaining: slot 5 of sub_140279890's call is not stored in the image (an LTCG-dropped argument not listed in
build/ltcg_dropped_args.json — worth adding after a call-site check); ours CSEs packet+8 into rsi; the image
reuses y's spill slot for the error int.
