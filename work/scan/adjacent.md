# Adjacent open functions to matched functions (Round 16)

Generated: 2026-12-23T17:38:56Z  
Origin/main: `d543793f4c3b5e390f241b436bddc1ec6aadb82a`  
Functions source: `origin/main:build/functions.json` (57333 functions, 40202 matched, 6998 open)  
Distance: nearest matched function before and after each open function, within 0x400 bytes. Skip-file VAs removed (2 open skipped).  
Pair count within 0x400: **5902**  
Open functions with a matched neighbour within 0x400: **4468**  
Open functions with a matched neighbour within 0x100: **1824**  
Pair count within 0x100: 1825  
Matched groups covering open neighbours: **4673**  

## Top 20 open functions by nearest distance, then open body size

| # | Open VA | Open B | Nearest matched VA | Matched B | Distance | Direction | Family |
|---:|---|---:|---|---:|---:|---|---|
| 1 | `140F5DDF0` | 327 | `140F5DDE0` | 8 | 0x10 (16) | before | game |
| 2 | `1408D8060` | 328 | `1408D8050` | 15 | 0x10 (16) | before | game |
| 3 | `1409D52D0` | 337 | `1409D52C0` | 15 | 0x10 (16) | before | freetype_1409 |
| 4 | `14023D5F0` | 358 | `14023D5E0` | 13 | 0x10 (16) | before | game |
| 5 | `141374A50` | 364 | `141374A40` | 5 | 0x10 (16) | before | game |
| 6 | `1409AE8F0` | 371 | `1409AE8E0` | 8 | 0x10 (16) | before | freetype_1409 |
| 7 | `140174210` | 387 | `140174200` | 3 | 0x10 (16) | before | game |
| 8 | `141065F40` | 387 | `141065F30` | 5 | 0x10 (16) | before | game |
| 9 | `140A5CD40` | 396 | `140A5CD30` | 13 | 0x10 (16) | before | game |
| 10 | `1401AD8F0` | 408 | `1401AD8E0` | 7 | 0x10 (16) | before | game |
| 11 | `1409BB2A0` | 423 | `1409BB290` | 8 | 0x10 (16) | before | freetype_1409 |
| 12 | `1410560C0` | 423 | `1410560B0` | 5 | 0x10 (16) | before | game |
| 13 | `14060BAC0` | 447 | `14060BAB0` | 9 | 0x10 (16) | before | game |
| 14 | `14132E120` | 450 | `14132E110` | 14 | 0x10 (16) | before | game |
| 15 | `1407D72B0` | 453 | `1407D72A0` | 3 | 0x10 (16) | before | game |
| 16 | `140171B20` | 454 | `140171B10` | 14 | 0x10 (16) | before | game |
| 17 | `1414F27A0` | 461 | `1414F2790` | 5 | 0x10 (16) | before | game |
| 18 | `140A1D3C0` | 465 | `140A1D3B0` | 5 | 0x10 (16) | before | game |
| 19 | `14091B560` | 469 | `14091B550` | 5 | 0x10 (16) | before | freetype_1409 |
| 20 | `140C321A0` | 476 | `140C32190` | 11 | 0x10 (16) | before | game |

## Round 17 usefulness filters (from the 5,902 base pairs)

- Filter 1, matched neighbour size >= 64 B: **4913** pairs survive
- Filter 2, matched neighbour size 0.5x to 1.5x open target size: **1155** pairs survive
- Filter 3, distance within 0x200: **562** pairs survive
- Filter 4, prefer the after neighbour when both directions qualify: **523** pairs survive (39 before pairs dropped)

## Top 20 useful pairs by distance, then open body size

| # | Open VA | Open B | Neighbour VA | Neighbour B | Distance | Direction | Family |
|---:|---|---:|---|---:|---:|---|---|
| 1 | `140EBF670` | 65 | `140EBF6C0` | 85 | 0x50 (80) | after | game |
| 2 | `140954B80` | 109 | `140954BF0` | 94 | 0x70 (112) | after | freetype_1409 |
| 3 | `140EBABD0` | 119 | `140EBAC50` | 178 | 0x80 (128) | after | game |
| 4 | `140EA66B0` | 326 | `140EA6600` | 174 | 0xb0 (176) | before | game |
| 5 | `140872F80` | 339 | `140872ED0` | 170 | 0xb0 (176) | before | game |
| 6 | `1400AED90` | 332 | `1400AECD0` | 184 | 0xc0 (192) | before | game |
| 7 | `140D08B40` | 348 | `140D08A70` | 198 | 0xd0 (208) | before | game |
| 8 | `1407EB2F0` | 375 | `1407EB220` | 200 | 0xd0 (208) | before | game |
| 9 | `1400FD190` | 322 | `1400FD0B0` | 209 | 0xe0 (224) | before | game |
| 10 | `140F7C750` | 343 | `140F7C670` | 213 | 0xe0 (224) | before | game |
| 11 | `140145530` | 402 | `140145450` | 209 | 0xe0 (224) | before | game |
| 12 | `140B253B0` | 423 | `140B252D0` | 216 | 0xe0 (224) | before | game |
| 13 | `140C9D560` | 425 | `140C9D480` | 224 | 0xe0 (224) | before | game |
| 14 | `141435120` | 322 | `141435030` | 232 | 0xf0 (240) | before | game |
| 15 | `140C548E0` | 361 | `140C547F0` | 235 | 0xf0 (240) | before | game |
| 16 | `140C21640` | 372 | `140C21550` | 232 | 0xf0 (240) | before | game |
| 17 | `1400FB650` | 377 | `1400FB560` | 229 | 0xf0 (240) | before | game |
| 18 | `1403A3BF0` | 438 | `1403A3B00` | 230 | 0xf0 (240) | before | game |
| 19 | `140B349A0` | 440 | `140B348B0` | 233 | 0xf0 (240) | before | game |
| 20 | `140077D60` | 452 | `140077C70` | 230 | 0xf0 (240) | before | game |

## Matched groups with open neighbours

- **140030DE0** (game, 12 B, source `queue/matched/140030DE0/candidate.cpp`): 1 open neighbours: 140030DF0 [before, 2550B]
- **1400346D0** (game, 12 B, source `queue/matched/1400346D0/candidate.cpp`): 1 open neighbours: 1400346E0 [before, 1808B]
- **140038B00** (game, 12 B, source `queue/matched/140038B00/candidate.cpp`): 1 open neighbours: 140038B10 [before, 733B]
- **140038E50** (game, 12 B, source `queue/matched/140038E50/candidate.cpp`): 1 open neighbours: 140038E60 [before, 1136B]
- **140039830** (game, 12 B, source `queue/matched/140039830/candidate.cpp`): 1 open neighbours: 140039840 [before, 1016B]
- **1400553D0** (game, 12 B, source `queue/matched/1400553D0/candidate.cpp`): 1 open neighbours: 1400553E0 [before, 3111B]
- **1400B17B0** (game, 8 B, source `queue/matched/1400B17B0/candidate.cpp`): 2 open neighbours: 1400B17C0 [before, 1110B], 1400B1510 [after, 669B]
- **14010BDB0** (game, 11 B, source `queue/matched/14010BDB0/candidate.cpp`): 2 open neighbours: 14010BDC0 [before, 532B], 14010BBC0 [after, 494B]
- **14014FB70** (game, 15 B, source `queue/matched/14014FB70/candidate.cpp`): 2 open neighbours: 14014FB80 [before, 948B], 14014FF40 [before, 447B]
- **140152D20** (game, 5 B, source `queue/matched/140152D20/candidate.cpp`): 1 open neighbours: 140152D30 [before, 3496B]
- **140161990** (game, 5 B, source `queue/matched/140161990/candidate.cpp`): 1 open neighbours: 1401619A0 [before, 675B]
- **140171B10** (game, 14 B, source `queue/matched/140171B10/candidate.cpp`): 1 open neighbours: 140171B20 [before, 454B]
- **140174200** (game, 3 B, source `queue/matched/140174200/candidate.cpp`): 1 open neighbours: 140174210 [before, 387B]
- **1401AD8E0** (game, 7 B, source `queue/matched/1401AD8E0/candidate.cpp`): 2 open neighbours: 1401AD8F0 [before, 408B], 1401ADC60 [before, 591B]
- **1401F3A60** (game, 10 B, source `queue/matched/1401F3A60/candidate.cpp`): 1 open neighbours: 1401F3A70 [before, 668B]
- **14023D5E0** (game, 13 B, source `queue/matched/14023D5E0/candidate.cpp`): 1 open neighbours: 14023D5F0 [before, 358B]
- **14024D920** (game, 9 B, source `queue/matched/14024D920/candidate.cpp`): 1 open neighbours: 14024D930 [before, 4784B]
- **1402E77F0** (game, 14 B, source `queue/matched/1402E77F0/candidate.cpp`): 2 open neighbours: 1402E7800 [before, 588B], 1402E7A50 [before, 628B]
- **14030A710** (game, 10 B, source `queue/matched/14030A710/candidate.cpp`): 2 open neighbours: 14030A720 [before, 607B], 14030A980 [before, 793B]
- **140311AA0** (game, 7 B, source `queue/matched/140311AA0/candidate.cpp`): 2 open neighbours: 140311AB0 [before, 716B], 140311D80 [before, 3040B]
- **140322680** (game, 14 B, source `queue/matched/140322680/candidate.cpp`): 2 open neighbours: 140322690 [before, 549B], 1403228C0 [before, 1001B]
- **140329080** (game, 11 B, source `queue/matched/140329080/candidate.cpp`): 2 open neighbours: 140329090 [before, 674B], 140329340 [before, 570B]
- **1403A2370** (game, 7 B, source `queue/matched/1403A2370/candidate.cpp`): 2 open neighbours: 1403A2380 [before, 1043B], 1403A2090 [after, 722B]
- **1403ABA60** (game, 11 B, source `queue/matched/1403ABA60/candidate.cpp`): 2 open neighbours: 1403ABA70 [before, 1684B], 1403AB7C0 [after, 669B]
- **1403BBD30** (game, 5 B, source `queue/matched/1403BBD30/candidate.cpp`): 1 open neighbours: 1403BBD40 [before, 1964B]
- **1403C4030** (D2Game, 16 B, source `queue/matched/1403C4030/candidate.cpp`): 1 open neighbours: 1403C4040 [before, 1624B]
- **1403D9750** (game, 15 B, source `queue/matched/1403D9750/candidate.cpp`): 1 open neighbours: 1403D9760 [before, 1418B]
- **1403FD720** (game, 9 B, source `queue/matched/1403FD720/candidate.cpp`): 1 open neighbours: 1403FD730 [before, 601B]
- **1404723F0** (game, 5 B, source `queue/matched/1404723F0/candidate.cpp`): 1 open neighbours: 140472400 [before, 1600B]
- **1404D7430** (game, 5 B, source `queue/matched/1404D7430/candidate.cpp`): 1 open neighbours: 1404D7440 [before, 1820B]
- **140521F20** (game, 9 B, source `queue/matched/140521F20/candidate.cpp`): 1 open neighbours: 140521F30 [before, 1779B]
- **1405554E0** (game, 10 B, source `queue/matched/1405554E0/candidate.cpp`): 1 open neighbours: 1405554F0 [before, 3762B]
- **14060BAB0** (game, 9 B, source `queue/matched/14060BAB0/candidate.cpp`): 1 open neighbours: 14060BAC0 [before, 447B]
- **14060FB00** (game, 16 B, source `queue/matched/14060FB00/candidate.cpp`): 3 open neighbours: 14060FB10 [before, 950B], 14060F840 [after, 697B], 14060FED0 [before, 673B]
- **140646620** (game, 10 B, source `queue/matched/140646620/candidate.cpp`): 2 open neighbours: 140646630 [before, 679B], 1406468E0 [before, 956B]
- **140651B50** (game, 5 B, source `queue/matched/140651B50/candidate.cpp`): 2 open neighbours: 140651B60 [before, 525B], 140651D70 [before, 5162B]
- **140665BC0** (game, 11 B, source `queue/matched/140665BC0/candidate.cpp`): 1 open neighbours: 140665BD0 [before, 1179B]
- **140682C60** (game, 14 B, source `queue/matched/140682C60/candidate.cpp`): 1 open neighbours: 140682C70 [before, 1872B]
- **1406B5E50** (game, 8 B, source `queue/matched/1406B5E50/candidate.cpp`): 1 open neighbours: 1406B5E60 [before, 926B]
- **1406C67A0** (game, 16 B, source `queue/matched/1406C67A0/candidate.cpp`): 2 open neighbours: 1406C67B0 [before, 1586B], 1406C65B0 [after, 490B]
- **1407069E0** (game, 9 B, source `queue/matched/1407069E0/candidate.cpp`): 1 open neighbours: 1407069F0 [before, 489B]
- **14076D130** (game, 5 B, source `queue/matched/14076D130/candidate.cpp`): 2 open neighbours: 14076D140 [before, 836B], 14076CF90 [after, 406B]
- **14076FEE0** (game, 12 B, source `queue/matched/14076FEE0/candidate.cpp`): 2 open neighbours: 14076FEF0 [before, 986B], 1407702D0 [before, 816B]
- **140781BA0** (game, 5 B, source `queue/matched/140781BA0/candidate.cpp`): 3 open neighbours: 140781BB0 [before, 765B], 1407819C0 [after, 470B], 140781EB0 [before, 847B]
- **1407970B0** (game, 5 B, source `queue/matched/1407970B0/candidate.cpp`): 1 open neighbours: 1407970C0 [before, 2026B]
- **1407BCE10** (game, 15 B, source `queue/matched/1407BCE10/candidate.cpp`): 1 open neighbours: 1407BCE20 [before, 664B]
- **1407BF660** (game, 15 B, source `queue/matched/1407BF660/candidate.cpp`): 1 open neighbours: 1407BF670 [before, 1052B]
- **1407D72A0** (game, 3 B, source `queue/matched/1407D72A0/candidate.cpp`): 1 open neighbours: 1407D72B0 [before, 453B]
- **1407E2140** (game, 6 B, source `queue/matched/1407E2140/candidate.cpp`): 1 open neighbours: 1407E2150 [before, 1506B]
- **140812D90** (game, 6 B, source `queue/matched/140812D90/candidate.cpp`): 1 open neighbours: 140812DA0 [before, 1127B]
- **14083E210** (game, 16 B, source `queue/matched/14083E210/candidate.cpp`): 1 open neighbours: 14083E220 [before, 1987B]
- **140856D80** (game, 6 B, source `queue/matched/140856D80/candidate.cpp`): 1 open neighbours: 140856D90 [before, 478B]
- **1408CF010** (game, 5 B, source `queue/matched/1408CF010/candidate.cpp`): 3 open neighbours: 1408CF020 [before, 916B], 1408CECD0 [after, 822B], 1408CF3C0 [before, 1217B]
- **1408D8050** (game, 15 B, source `queue/matched/1408D8050/candidate.cpp`): 3 open neighbours: 1408D8060 [before, 328B], 1408D7E80 [after, 452B], 1408D7C90 [after, 492B]
- **1408E1660** (game, 3 B, source `queue/matched/1408E1660/candidate.cpp`): 1 open neighbours: 1408E1670 [before, 12344B]
- **14090BFD0** (freetype_1409, 5 B, source `queue/matched/14090BFD0/candidate.cpp`): 1 open neighbours: 14090BFE0 [before, 505B]
- **14091B550** (freetype_1409, 5 B, source `queue/matched/14091B550/candidate.cpp`): 2 open neighbours: 14091B560 [before, 469B], 14091B320 [after, 560B]
- **140927FA0** (freetype_1409, 16 B, source `queue/matched/140927FA0/candidate.cpp`): 1 open neighbours: 140927FB0 [before, 754B]
- **140957870** (freetype_1409, 5 B, source `queue/matched/140957870/candidate.cpp`): 1 open neighbours: 140957880 [before, 929B]
- **1409887A0** (freetype_1409, 6 B, source `queue/matched/1409887A0/candidate.cpp`): 1 open neighbours: 1409887B0 [before, 729B]
- **14098A060** (freetype_1409, 5 B, source `queue/matched/14098A060/candidate.cpp`): 1 open neighbours: 14098A070 [before, 525B]
- **140990420** (freetype_1409, 15 B, source `queue/matched/140990420/candidate.cpp`): 3 open neighbours: 140990430 [before, 975B], 140990110 [after, 777B], 140990800 [before, 1881B]
- **1409A3100** (freetype_1409, 16 B, source `queue/matched/1409A3100/candidate.cpp`): 1 open neighbours: 1409A3110 [before, 536B]
- **1409A6390** (freetype_1409, 6 B, source `queue/matched/1409A6390/candidate.cpp`): 2 open neighbours: 1409A63A0 [before, 548B], 1409A65D0 [before, 629B]
- **1409AE8E0** (freetype_1409, 8 B, source `queue/matched/1409AE8E0/candidate.cpp`): 1 open neighbours: 1409AE8F0 [before, 371B]
- **1409BB290** (freetype_1409, 8 B, source `queue/matched/1409BB290/candidate.cpp`): 1 open neighbours: 1409BB2A0 [before, 423B]
- **1409C1750** (freetype_1409, 8 B, source `queue/matched/1409C1750/candidate.cpp`): 1 open neighbours: 1409C1760 [before, 3904B]
- **1409C6D70** (freetype_1409, 5 B, source `queue/matched/1409C6D70/candidate.cpp`): 2 open neighbours: 1409C6D80 [before, 2873B], 1409C6BE0 [after, 396B]
- **1409D0890** (freetype_1409, 12 B, source `queue/matched/1409D0890/candidate.cpp`): 1 open neighbours: 1409D08A0 [before, 3022B]
- **1409D52C0** (freetype_1409, 15 B, source `queue/matched/1409D52C0/candidate.cpp`): 1 open neighbours: 1409D52D0 [before, 337B]
- **1409EEBE0** (freetype_1409, 8 B, source `queue/matched/1409EEBE0/candidate.cpp`): 1 open neighbours: 1409EEBF0 [before, 866B]
- **140A1D3B0** (game, 5 B, source `queue/matched/140A1D3B0/candidate.cpp`): 2 open neighbours: 140A1D3C0 [before, 465B], 140A1D5A0 [before, 405B]
- **140A1DB30** (game, 12 B, source `queue/matched/140A1DB30/candidate.cpp`): 1 open neighbours: 140A1DB40 [before, 1146B]
- **140A2B2D0** (game, 11 B, source `queue/matched/140A2B2D0/candidate.cpp`): 1 open neighbours: 140A2B2E0 [before, 529B]
- **140A2B510** (game, 5 B, source `queue/matched/140A2B510/candidate.cpp`): 1 open neighbours: 140A2B520 [before, 1225B]
- **140A3B960** (game, 13 B, source `queue/matched/140A3B960/candidate.cpp`): 2 open neighbours: 140A3B970 [before, 612B], 140A3BBE0 [before, 1897B]
- **140A42E80** (game, 8 B, source `queue/matched/140A42E80/candidate.cpp`): 1 open neighbours: 140A42E90 [before, 644B]
- **140A44080** (game, 5 B, source `queue/matched/140A44080/candidate.cpp`): 1 open neighbours: 140A44090 [before, 5426B]
- **140A5CD30** (game, 13 B, source `queue/matched/140A5CD30/candidate.cpp`): 2 open neighbours: 140A5CD40 [before, 396B], 140A5CED0 [before, 1989B]
- **140B22730** (game, 3 B, source `queue/matched/140B22730/candidate.cpp`): 1 open neighbours: 140B22740 [before, 515B]
- ... 4593 more matched groups in adjacent.json
