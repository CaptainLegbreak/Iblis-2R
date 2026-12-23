# Matched-neighbour open targets

Generated: 2026-12-23T14:12:33Z  
Origin/main: `8ccd0ce38f51cb63242c5d912001cc1c0801c251`  
Method: open target functions (state not middleware/protected/missing, not in origin queue matched/attempted/submitted/claimed/untried/equivalent, not on any work/scan released list) paired with origin queue/matched functions with size gap <= 12 bytes, same string set, same relocation count, same area (shared callee family or non-empty same string set, and no differing known module), callee-set Jaccard >= 0.50 and constant-set Jaccard >= 0.50, with at least one shared callee or two shared constants; sorted smallest open body first, then smallest size gap

- open target candidates: 6945 (6945 analyzed)
- matched candidates: 35912 (35859 analyzed)
- pairs found: **22** (13 unique open targets, 16 unique matched neighbours)
- pairs with identical callee set: 0
- pairs with identical string set: 22
- pairs with identical relocation set: 22

Rank: smallest open body first, then smallest size gap.

| Rank | Open VA | Open B | Matched VA | Matched B | Gap | Same callees | Callee J | Const J | Same strings | Same relocs | Open state |
|---:|---|---:|---|---:|---:|---|---:|---:|---|---|---|
| 1 | 0x00000001404931F0 | 509 | 0x0000000140495020 | 513 | 4 | no | 0.67 | 0.61 | yes | yes | unattributed |
| 2 | 0x0000000140490130 | 514 | 0x0000000140495020 | 513 | 1 | no | 0.75 | 0.69 | yes | yes | unattributed |
| 3 | 0x0000000140B19890 | 517 | 0x0000000140BBFFA0 | 524 | 7 | no | 0.58 | 0.67 | yes | yes | unattributed |
| 4 | 0x000000014090AD20 | 520 | 0x000000014063D5F0 | 522 | 2 | no | 0.50 | 0.50 | yes | yes | unattributed |
| 5 | 0x0000000140923670 | 524 | 0x0000000140BBFFA0 | 524 | 0 | no | 0.58 | 0.62 | yes | yes | unattributed |
| 6 | 0x0000000140D5ED50 | 526 | 0x00000001402EC290 | 532 | 6 | no | 0.60 | 0.57 | yes | yes | unattributed |
| 7 | 0x0000000140D5ED50 | 526 | 0x0000000140D1BA40 | 535 | 9 | no | 0.60 | 0.67 | yes | yes | unattributed |
| 8 | 0x0000000140D17190 | 528 | 0x00000001402EC290 | 532 | 4 | no | 0.75 | 0.50 | yes | yes | unattributed |
| 9 | 0x0000000140D17190 | 528 | 0x0000000140105440 | 534 | 6 | no | 0.75 | 0.50 | yes | yes | unattributed |
| 10 | 0x0000000140D17190 | 528 | 0x0000000140D1BA40 | 535 | 7 | no | 0.75 | 0.57 | yes | yes | unattributed |
| 11 | 0x0000000140D17190 | 528 | 0x00000001408871D0 | 518 | 10 | no | 0.60 | 0.57 | yes | yes | unattributed |
| 12 | 0x000000014080FE10 | 550 | 0x0000000140810790 | 559 | 9 | no | 0.67 | 1.00 | yes | yes | unattributed |
| 13 | 0x000000014080FE10 | 550 | 0x00000001408109C0 | 559 | 9 | no | 0.67 | 1.00 | yes | yes | unattributed |
| 14 | 0x000000014080FE10 | 550 | 0x0000000140811E50 | 561 | 11 | no | 0.67 | 1.00 | yes | yes | unattributed |
| 15 | 0x000000014090A200 | 604 | 0x00000001406FE770 | 596 | 8 | no | 0.67 | 0.50 | yes | yes | unattributed |
| 16 | 0x0000000140494BE0 | 625 | 0x00000001404AC070 | 624 | 1 | no | 0.64 | 0.50 | yes | yes | unattributed |
| 17 | 0x0000000140494BE0 | 625 | 0x000000014049FC90 | 627 | 2 | no | 0.70 | 0.58 | yes | yes | unattributed |
| 18 | 0x0000000140494BE0 | 625 | 0x00000001404A0090 | 635 | 10 | no | 0.78 | 0.60 | yes | yes | unattributed |
| 19 | 0x0000000140496970 | 630 | 0x000000014049FC90 | 627 | 3 | no | 0.64 | 0.53 | yes | yes | unattributed |
| 20 | 0x0000000140496970 | 630 | 0x00000001404A0090 | 635 | 5 | no | 0.70 | 0.53 | yes | yes | unattributed |
| 21 | 0x00000001401FDC50 | 705 | 0x0000000140451BA0 | 711 | 6 | no | 0.64 | 0.67 | yes | yes | unattributed |
| 22 | 0x00000001403B6F70 | 832 | 0x0000000140468500 | 823 | 9 | no | 0.52 | 0.50 | yes | yes | unattributed |
