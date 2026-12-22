
## 2r-cl07 (claude), 2026-12-22 18:24:03Z

# 0x140E0A9B0

Result: ours 395 vs 394 bytes; same blocks; left: world pointer / stamp in rsi/r14 swapped, and the node source address formed as (r15+8)+rbx*8 where the image has r15+(rbx+1)*8.
Skeleton world-transform update for bones pBones[nFirst..0] (walks down from nFirst; nLast only gates the call). Args: skeleton (bones 0xA4 bytes at +0xC, parent at +8), nFirst, nLast, bone index list, node cache {count, nodes 0x50 bytes at +4 (packed), stamp +0x10}, an unused 6th argument, pose {world matrices at +4}. Bumps the cache stamp (wrap to 0 clears every node's stamp at +0x4C and restarts at 1). The identity matrix 0x1416B7D60 is used in place when 16-aligned, else copied with movaps loads/movups stores (reproduced with _mm_load_ps/_mm_storeu_ps into a plain 4x4 local). Each bone: 0x140E0A3F0(&node.source (+8), parent world or identity, &world[bone]); node stamp = stamp. Taking the node reference and the output pointer before the parent lookup gave the image's order.
Tried: qword-typed source, a base-class source, explicit qword indexing, stamp/world declaration order, stamp re-read.
