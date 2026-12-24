
## 2r-l22d (claude), 2026-12-24 00:46:01Z

0x14048D350: right shape and size. Left: the image keeps the target in r12 and the found unit in r15, this source the other way round. It also needs argument 2 of 0x140466400 in the reviewed table (asked for).

## 2r-l22d (claude), 2026-12-24 01:27:40Z

# 0x14048D350

Distance 18.1. Every instruction is there. Left: the image keeps pGame in r14, pTarget in r12 and pFound in r15; ours has the three rotated. 0x140466400 argument 2 is unused and in the table (0 passed). Tried: declaration orders, helpers for the search and the walk, 5 permuter rounds.
