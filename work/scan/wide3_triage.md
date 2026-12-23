# wide3 target group triage (19 open target groups)

Date: 2026-12-23. Source: `work/scan/round_twins_wide3.json` (27 target groups; 8 excluded:
g141, g143, g145, g151, g152, g160, g163, g175). Sizes and callees from `build/functions.json`
and `work/scan/disasm_orig.py`; nearest matched from the matched set on origin/main
(`queue/matched/*/candidate.cpp`), compared by token shape, callees, constants and offsets.
Shape similarity check: no open member has a matched token-shape twin at ratio >= 0.50.
Group g183 is included by request; its member 140836EC0 is held by another lane
(`queue/claimed/140836EC0.json`).

| Group | Members (VA, bytes) | Nearest matched function | Shape | Verdict |
|---|---|---|---|---|
| g154_mov_mov_mov_mov | 140B3B6C0 (474), 140B3BF60 (477) | 140B3B380 (297), 140B3BB00 (300) | TACT config list-field parser; splits value on whitespace, allocates array via 140B1BA90, parses items with field->pfnParse, logs via 140BD1C10, writes array pointer and count into the current record (8-byte record / 0xB0-byte record). Matched siblings 140B3B380/140B3BB00 call these two by address ("list fields go to 0x140B3B6C0 / 0x140B3BF60"). | promising (tested; became one-shape wall, released this round) |
| g162_push_push_push_lea | 140C16EE0 (542), 140C165C0 (551), 140C169F0 (551) | 14008BFE0 (542), 140C123F0 (260) | ClientChatService command handlers; strings "Cannot ... non-channel streams", "ClientChatService", D2CommandChannelResponse*Failed; 8 shared callees (14005EDE0, 14005F1C0, 14004C3C50, 1400BB4BD0, 1400BD1C10, 1400C062C0, 1400C12500, 14156DEB0) plus one unique call and string set per member. | promising |
| g164_mov_mov_push_push | 14041F480 (560), 140B745C0 (576) | 1405B5160 (498), 140B74950 (511) | Introsort over 0x10-byte (key, value) records; recursive self-call plus insertion/median helper (14041F960/14041FAB0 and 140B74800); 32 xmm. Matched sort siblings are heap-sort fallbacks (140B74950, 140B72040), not introsort drivers. | promising |
| g167_push_push_push_push | 1405912E0 (571), 140846B80 (587) | 1408759D0 (619) | JSON + EnTT meta loader; calls JSON document/parse helpers (140069180, 140069EC0, 14006A120, 14007990? no: 14007C8A30), EnTT meta helpers (140083FD00, 1400840450, 1400840C20, 14006E4C00) and one unique call (1400702140 / 14006E4C00); 4-5 shared callees with matched JSON loader 1408759D0. | promising |
| g176_push_push_push_push | 1405ADF10 (719), 1405F66B0 (719), 1405ACB50 (727) | 1409541D0 (712), 1408E13C0 (669), 1405ADB20 (744), 1405AC710 (824) | Resource loader load/wait wrapper; default names "[default_overlay]", "[default_scene]", "[default_unit]"; calls registry 1407B9990, 1407B9D60, Path/Request helpers 1400111C30, 140057C900, 14005F1C0, 140066270, 140069E00 and one per-type builder call (1405ADB20, 1405F7240, 1405AC710); 1405ADB20 and 1405AC710 are already matched. | promising |
| g149_mov_mov_mov_mov | 141033270 (417), 141032BD0 (438) | 140A495E0 (420), 1409D7A40 (391) | Large D3D/vtable struct mixer over xmm state; calls 140F3DFC0, 14107B220, 141571240, 14156DEB0; virtual call [rax+8]; stack cookie 14198B178; 28-33 xmm instructions. | one-shape wall |
| g156_push_push_push_push | 140A29BE0 (509), 140A42090 (525) | 140BC66E0 (456), 140A57630 (548) | pm_dx11-style string/array builder with chkstk alloca, virtual Allocate, lock xadd on 141D0B0CC and memcpy; only runtime calls 14156DEB0, 14156ED20, 1415714E0. | one-shape wall |
| g159_mov_mov_mov_push | 140663430 (514), 140662EA0 (528), 140C1B060 (528), 1406628F0 (534) | 1407FA1A0 (557), 1414D7790 (471) | Container/buffer rebuild loop with three local helpers, mirrored in a second module run (1406587F0/14065DEA0/14065E150 vs 1400C04870/140C2EA70/140C2EBE0); 13 xmm. | one-shape wall |
| g165_push_push_push_sub | 1410CB810 (561), 1410CAFD0 (569) | 141334DD0 (540), 140B75BD0 (545) | Float-array loop, no calls, 56 xmm; reads [r8], [r8+8] and shifts index by 2. | one-shape wall |
| g166_push_push_push_sub | 1410CA7D0 (565), 1410C9F70 (573) | 1405B14C0 (508), 140B75BD0 (553) | Float-array loop, no calls, 56 xmm; sibling of g165 with an extra [rcx+0x30] load. | one-shape wall |
| g172_sub_movaps_movaps_movaps | 1400213C0 (609), 140021630 (632) | 140C924F0 (558), 140C922A0 (567) | SSE vector/matrix math kernel, no calls, 96-101 xmm, global 14275CB60. | one-shape wall |
| g173_push_push_push_push | 140C194F0 (633), 140C19800 (633), 140661EE0 (669) | 14070F890 (675), 140268210 (597) | Container/string operation with four local helpers per member in three module runs (140C11020/140C13CD0/140C1ACE0/140C1AEA0; 140C04870/140C1B270/140C1B430/140C2EBE0; 1406587F0/14065E150/140662B10/140662CE0); 6 xmm. | one-shape wall |
| g174_mov_mov_mov_push | 140E162B0 (657), 140E15120 (687) | 1406D2640 (629), 14051BA90 (721) | Float math loop; calls only runtime 14156DEB0 and 1415714E0; stack cookie 14198B178; 35 xmm. | one-shape wall |
| g178_push_mov_mov_mov | 140022DE5 (727), 140023461 (744) | 140964FA0 (744), 1408C28A0 (697) | SSE vector math kernel with many movaps/movdqa, no calls, 104-108 xmm. | one-shape wall |
| g180_push_mov_mov_mov | 140023B0C (765), 1400241DC (782) | 1408D27A0 (717), 140964FA0 (745) | SSE vector math kernel with many movaps/movdqa, no calls, 118-122 xmm. | one-shape wall |
| g184_push_push_push_push | 1411247B0 (859), 141118450 (891) | 141107840 (902), 141109E60 (961) | Service/UI state function; byte flag at [rcx+0x70] vs [rcx+0x2c8]; nine shared game callees (14005F1C0, 140A7CCF0, 140C0A610, 140C0FDC0, 140C51C60, 1410EFBA0, 141175800, 1411765B0, 14156DEB0) plus one unique call. | one-shape wall |
| g185_push_push_push_sub | 140C9F350 (878), 140C9EEC0 (909) | 14141F300 (827), 14143AE60 (833) | Game data/table setup function with six shared callees and one unique call; table global runs 141D22618 and 141D22698; 10 xmm. | one-shape wall |
| g186_push_push_push_lea | 140EED8D0 (950), 140EEDFD0 (973) | 14140C5C0 (977), 1409E08D0 (905) | Large indexed loop; calls 1407E3030, 140805FC0, 140EEFC10; global 141DE7278; 9 xmm. | one-shape wall |
| g183_mov_push_push_push | 140836EC0 (813), 1405AD0C0 (816), 1406452A0 (845) | 14070DA10 (877), 1408447A0 (850) | Game service/loader template with eleven shared callees and one unique call per member; 140836EC0 is claimed by another lane. | not worth it (claimed by another lane) |

## Summary

- promising: 5 (g154, g162, g164, g167, g176)
- one-shape wall: 13 (g149, g156, g159, g165, g166, g172, g173, g174, g178, g180, g184, g185, g186)
- not worth it: 1 (g183, claimed by another lane)

## Round result

g154 was taken as the top promising group. The rewrite from matched siblings 140B3B380/140B3BB00
compiled to 481 vs 474 bytes (140B3B6C0) and 484 vs 477 bytes (140B3BF60). The parse loop and
log block match. The diff is a compiler register pick and loop rotation only: original keeps the
count byte in al and the scan pointer in r8; our build uses r8b and r10, and sinks the rbx/r14
saves around the Allocate call instead of saving rbx/rbp/rsi/rdi in the prologue. Both members
were released to `queue/attempted` with that exact line.
