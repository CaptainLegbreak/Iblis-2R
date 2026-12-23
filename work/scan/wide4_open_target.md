# wide4 still-open target supply (build/functions.json family filter)

Source scan: `work/scan/round_twins_wide4.json` (139 groups, 243 open flags, scan origin_main `2b54987223897584985a73eaffb7f8204a221d30`).
Family source: `build/functions.json` field 3 (`state`) on origin/main, sha `c9a468a6cf08cfb50ea8433fa6cb7263b585bdcb` (local copy agrees).
Library name per member: the scan `module` tag (from `names.csv`).

Filter rule: a member is still open when scan `open` is true and its VA is not in origin/main `queue/matched`, `queue/attempted`, `queue/submitted`, `queue/claimed`, `queue/untried` or `queue/equivalent`.
A group survives only when at least one still-open member has a family other than `middleware` in `build/functions.json`.

## Result

- Survivor groups with real target members: **0**
- Survivor open members: **0**
- Still-open wide4 groups (all dropped as middleware): **101**, open members: **205**
- Scan open members already closed on origin/main since the scan: **38** (attempted 10, matched 18, submitted 10)
- Still-open member families in `build/functions.json`: middleware 205
- Still-open members by library module: protobuf 72, FMOD 60, bgs-sdk 30, MSVC runtime 19, Botan 17, ICU 3, NVIDIA NGX 2, libvpx 2
- Still-open groups by scan class and verdict: middleware/one-shape 11, middleware/sibling 90

## Survivors

None. Every still-open member of every still-open wide4 group is family `middleware` in `build/functions.json`.
The only scan-open member with family `unattributed` was `0x00000001410310C0` (g034, 1013 bytes); it is already in `queue/attempted` on origin/main.

## Appendix: dropped still-open groups (all open members middleware)

| group | scan class | verdict | spread | open VA | size | functions.json family | library module |
|---|---|---|---|---|---|---|---|
| g035 | middleware | sibling | 0 | 0x0000000140DBF420 | 16 | middleware | FMOD |
| g038 | middleware | sibling | 0 | 0x0000000140DE12B0 | 17 | middleware | FMOD |
| g048 | middleware | sibling | 0 | 0x0000000141571D88 | 25 | middleware | MSVC runtime |
| g054 | middleware | sibling | 0 | 0x00000001415A5510 | 32 | middleware | MSVC runtime |
| g056 | middleware | sibling | 0 | 0x0000000140DA36C0 | 33 | middleware | FMOD |
| g057 | middleware | sibling | 0 | 0x000000014112EBE0 | 40 | middleware | bgs-sdk |
|  |  |  | 0 | 0x00000001411520E0 | 40 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141159520 | 40 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141164C90 | 40 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141164CC0 | 40 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014116A2C0 | 40 | middleware | bgs-sdk |
| g059 | middleware | sibling | 0 | 0x000000014156EA98 | 43 | middleware | MSVC runtime |
| g064 | middleware | sibling | 0 | 0x0000000140DBF430 | 77 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC79F0 | 77 | middleware | FMOD |
| g065 | middleware | sibling | 0 | 0x0000000140D82780 | 82 | middleware | FMOD |
|  |  |  | 0 | 0x0000000141158680 | 82 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141162830 | 82 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014147E580 | 82 | middleware | Botan |
| g067 | middleware | sibling | 0 | 0x0000000140DD92B0 | 91 | middleware | FMOD |
| g068 | middleware | sibling | 0 | 0x0000000141158740 | 99 | middleware | bgs-sdk |
| g069 | middleware | sibling | 0 | 0x0000000141158910 | 99 | middleware | bgs-sdk |
| g070 | middleware | sibling | 0 | 0x0000000140E5BE80 | 101 | middleware | libvpx |
|  |  |  | 0 | 0x0000000140E60310 | 101 | middleware | libvpx |
| g071 | middleware | sibling | 0 | 0x0000000140A98A10 | 104 | middleware | protobuf |
| g072 | middleware | sibling | 0 | 0x0000000140AC1380 | 107 | middleware | ICU |
|  |  |  | 0 | 0x0000000140B0D4B0 | 107 | middleware | ICU |
|  |  |  | 0 | 0x0000000140B0D660 | 107 | middleware | ICU |
| g074 | middleware | sibling | 0 | 0x0000000140A91800 | 118 | middleware | protobuf |
| g076 | middleware | sibling | 0 | 0x0000000140A7E270 | 122 | middleware | protobuf |
| g077 | middleware | sibling | 0 | 0x0000000140A90BF0 | 124 | middleware | protobuf |
| g078 | middleware | sibling | 0 | 0x0000000141467820 | 124 | middleware | Botan |
|  |  |  | 0 | 0x000000014149BD00 | 124 | middleware | Botan |
| g079 | middleware | sibling | 0 | 0x0000000140A9BD60 | 126 | middleware | protobuf |
| g080 | middleware | sibling | 0 | 0x0000000140AA1060 | 130 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA2CF0 | 130 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA3710 | 130 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA4070 | 130 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA4950 | 130 | middleware | protobuf |
| g083 | middleware | sibling | 0 | 0x0000000140A6BF50 | 138 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A6C1F0 | 138 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A80830 | 138 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A94E40 | 138 | middleware | protobuf |
| g088 | middleware | sibling | 0 | 0x0000000140AA5290 | 142 | middleware | protobuf |
| g089 | middleware | sibling | 0 | 0x0000000140A7E590 | 148 | middleware | protobuf |
| g091 | middleware | sibling | 0 | 0x0000000140A69D80 | 151 | middleware | protobuf |
| g092 | middleware | sibling | 0 | 0x0000000140A96710 | 152 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA7D00 | 152 | middleware | protobuf |
| g097 | middleware | sibling | 0 | 0x0000000141138FC0 | 168 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014114DB70 | 168 | middleware | bgs-sdk |
|  |  |  | 0 | 0x00000001411507B0 | 168 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141151850 | 168 | middleware | bgs-sdk |
|  |  |  | 0 | 0x00000001411589E0 | 168 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141158A90 | 168 | middleware | bgs-sdk |
| g098 | middleware | sibling | 0 | 0x0000000140A91E60 | 171 | middleware | protobuf |
| g099 | middleware | sibling | 0 | 0x0000000140A967B0 | 173 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA7DA0 | 173 | middleware | protobuf |
| g101 | middleware | sibling | 0 | 0x0000000140AA6DA0 | 178 | middleware | protobuf |
| g103 | middleware | sibling | 0 | 0x0000000140A90920 | 215 | middleware | protobuf |
| g105 | middleware | sibling | 0 | 0x0000000140A920C0 | 217 | middleware | protobuf |
| g106 | middleware | sibling | 0 | 0x0000000140A9BC70 | 233 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA4F40 | 233 | middleware | protobuf |
| g108 | middleware | sibling | 0 | 0x0000000140AA1C30 | 251 | middleware | protobuf |
| g109 | middleware | sibling | 0 | 0x0000000140A7B6B0 | 253 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A7B7B0 | 253 | middleware | protobuf |
| g110 | middleware | sibling | 0 | 0x0000000141451590 | 260 | middleware | Botan |
|  |  |  | 0 | 0x00000001414516A0 | 260 | middleware | Botan |
| g111 | middleware | sibling | 0 | 0x0000000140A9CFB0 | 261 | middleware | protobuf |
| g112 | middleware | sibling | 0 | 0x0000000140A98AF0 | 267 | middleware | protobuf |
| g113 | middleware | sibling | 0 | 0x0000000140A9C140 | 270 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A9DB90 | 270 | middleware | protobuf |
| g114 | middleware | sibling | 0 | 0x0000000140AA83C0 | 282 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA84E0 | 282 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA8600 | 282 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA8D70 | 282 | middleware | protobuf |
| g115 | middleware | sibling | 0 | 0x0000000140A9BDE0 | 350 | middleware | protobuf |
| g116 | middleware | sibling | 0 | 0x0000000140AAF3B0 | 363 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AAF520 | 363 | middleware | protobuf |
| g117 | middleware | sibling | 0 | 0x0000000140AA8240 | 378 | middleware | protobuf |
| g118 | middleware | sibling | 0 | 0x0000000140A9E9D0 | 434 | middleware | protobuf |
| g119 | middleware | sibling | 0 | 0x0000000141164950 | 450 | middleware | bgs-sdk |
| g120 | middleware | sibling | 0 | 0x0000000140A9A8A0 | 474 | middleware | protobuf |
| g121 | middleware | sibling | 0 | 0x0000000140A96440 | 493 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA7B10 | 493 | middleware | protobuf |
| g123 | middleware | sibling | 0 | 0x0000000140AA87F0 | 518 | middleware | protobuf |
| g124 | middleware | sibling | 0 | 0x0000000140AA8A00 | 580 | middleware | protobuf |
| g129 | middleware | one-shape | 0 | 0x0000000140DB5740 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DB57C0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DB8CB0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC0090 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC22B0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC3480 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC3500 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC8F50 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCA730 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCECB0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCED30 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDC060 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDC080 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDC0A0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDC0F0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDC60 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDC80 | 21 | middleware | FMOD |
| g133 | middleware | one-shape | 0 | 0x000000014158BAA8 | 70 | middleware | MSVC runtime |
| g134 | middleware | one-shape | 0 | 0x0000000140AA8720 | 124 | middleware | protobuf |
| g135 | middleware | one-shape | 0 | 0x0000000140A9BF40 | 130 | middleware | protobuf |
| g136 | middleware | one-shape | 0 | 0x0000000140A963A0 | 145 | middleware | protobuf |
| g137 | middleware | one-shape | 0 | 0x0000000140A6A830 | 410 | middleware | protobuf |
| g138 | middleware | one-shape | 0 | 0x0000000140A904E0 | 412 | middleware | protobuf |
| g139 | middleware | one-shape | 0 | 0x0000000140AAF210 | 412 | middleware | protobuf |
| g075 | middleware | sibling | 1 | 0x0000000140A9CF00 | 122 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A9E920 | 122 | middleware | protobuf |
| g082 | middleware | sibling | 1 | 0x0000000140A8FBE0 | 134 | middleware | protobuf |
| g093 | middleware | sibling | 1 | 0x0000000140A9C250 | 153 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140A9DCA0 | 153 | middleware | protobuf |
| g094 | middleware | sibling | 1 | 0x0000000140AA6D00 | 158 | middleware | protobuf |
| g100 | middleware | sibling | 1 | 0x0000000141129080 | 174 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141129130 | 174 | middleware | bgs-sdk |
| g104 | middleware | sibling | 1 | 0x0000000140A91FE0 | 216 | middleware | protobuf |
| g130 | middleware | one-shape | 1 | 0x0000000140DADFA0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DB57E0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DB6A80 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DB8CD0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DBADB0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DBF1B0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DBFF20 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC2040 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC2770 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC3520 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC4760 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC8F70 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC98D0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DC9A60 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCAAC0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCB990 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCC020 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCE000 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DCED50 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DD0AE0 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DD1C80 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DD8110 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDC040 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDC20 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDC40 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDD50 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDDD70 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDF070 | 21 | middleware | FMOD |
|  |  |  | 0 | 0x0000000140DDFB50 | 21 | middleware | FMOD |
| g061 | middleware | sibling | 2 | 0x000000014112EB00 | 59 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014112EB40 | 59 | middleware | bgs-sdk |
| g066 | middleware | sibling | 2 | 0x000000014153D540 | 85 | middleware | NVIDIA NGX |
|  |  |  | 0 | 0x000000014153D5A0 | 85 | middleware | NVIDIA NGX |
| g084 | middleware | sibling | 2 | 0x00000001414658A0 | 140 | middleware | Botan |
|  |  |  | 0 | 0x0000000141465AA0 | 140 | middleware | Botan |
|  |  |  | 0 | 0x0000000141465B70 | 140 | middleware | Botan |
| g107 | middleware | sibling | 2 | 0x0000000140AA8F30 | 237 | middleware | protobuf |
| g051 | middleware | sibling | 3 | 0x000000014149A2D0 | 28 | middleware | Botan |
| g060 | middleware | sibling | 3 | 0x0000000141465860 | 58 | middleware | Botan |
|  |  |  | 0 | 0x0000000141465A60 | 58 | middleware | Botan |
|  |  |  | 0 | 0x0000000141465B30 | 58 | middleware | Botan |
|  |  |  | 0 | 0x0000000141465C00 | 58 | middleware | Botan |
|  |  |  | 0 | 0x0000000141498E20 | 58 | middleware | Botan |
|  |  |  | 0 | 0x0000000141499AD0 | 58 | middleware | Botan |
| g095 | middleware | sibling | 3 | 0x0000000140A7E630 | 164 | middleware | protobuf |
| g096 | middleware | sibling | 3 | 0x0000000140AA5840 | 169 | middleware | protobuf |
| g044 | middleware | sibling | 4 | 0x0000000141466020 | 27 | middleware | Botan |
| g053 | middleware | sibling | 4 | 0x000000014156496C | 34 | middleware | MSVC runtime |
| g058 | middleware | sibling | 4 | 0x000000014157044C | 42 | middleware | MSVC runtime |
| g073 | middleware | sibling | 4 | 0x0000000140A96330 | 111 | middleware | protobuf |
|  |  |  | 0 | 0x0000000140AA7AA0 | 111 | middleware | protobuf |
| g081 | middleware | sibling | 4 | 0x0000000140AA5030 | 130 | middleware | protobuf |
| g085 | middleware | sibling | 4 | 0x0000000140A9EB90 | 142 | middleware | protobuf |
| g086 | middleware | sibling | 4 | 0x0000000140A9D0C0 | 141 | middleware | protobuf |
| g102 | middleware | sibling | 4 | 0x0000000140AA9020 | 205 | middleware | protobuf |
| g122 | middleware | sibling | 4 | 0x0000000140AA5460 | 507 | middleware | protobuf |
| g062 | middleware | sibling | 5 | 0x0000000141547F04 | 65 | middleware | MSVC runtime |
| g039 | middleware | sibling | 6 | 0x0000000140DC75D0 | 17 | middleware | FMOD |
|  |  |  | 0 | 0x0000000141159620 | 18 | middleware | bgs-sdk |
| g050 | middleware | sibling | 8 | 0x000000014159FC44 | 31 | middleware | MSVC runtime |
| g090 | middleware | sibling | 9 | 0x0000000141128F40 | 150 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014114CF40 | 150 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014114CFE0 | 150 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014112EA60 | 151 | middleware | bgs-sdk |
|  |  |  | 0 | 0x0000000141166420 | 159 | middleware | bgs-sdk |
| g131 | middleware | one-shape | 9 | 0x0000000140DFF040 | 27 | middleware | FMOD |
|  |  |  | 0 | 0x0000000141462B30 | 33 | middleware | Botan |
| g132 | middleware | one-shape | 9 | 0x0000000140DCC800 | 34 | middleware | FMOD |
| g041 | middleware | sibling | 10 | 0x0000000140DE0FB0 | 30 | middleware | FMOD |
| g087 | middleware | sibling | 10 | 0x0000000140A7E2F0 | 149 | middleware | protobuf |
| g042 | middleware | sibling | 11 | 0x0000000141583138 | 30 | middleware | MSVC runtime |
| g045 | middleware | sibling | 11 | 0x0000000140DB5B00 | 33 | middleware | FMOD |
| g036 | middleware | sibling | 12 | 0x000000014156E750 | 19 | middleware | MSVC runtime |
| g052 | middleware | sibling | 12 | 0x0000000140DC4310 | 41 | middleware | FMOD |
| g063 | middleware | sibling | 14 | 0x0000000141159560 | 86 | middleware | bgs-sdk |
|  |  |  | 0 | 0x00000001411595C0 | 86 | middleware | bgs-sdk |
|  |  |  | 0 | 0x000000014115E700 | 87 | middleware | bgs-sdk |
| g049 | middleware | sibling | 15 | 0x0000000140DA87F0 | 40 | middleware | FMOD |
| g046 | middleware | sibling | 22 | 0x0000000141570D4C | 24 | middleware | MSVC runtime |
|  |  |  | 0 | 0x0000000141570D64 | 24 | middleware | MSVC runtime |
|  |  |  | 0 | 0x0000000141580F48 | 46 | middleware | MSVC runtime |
| g037 | middleware | sibling | 23 | 0x00000001415A3CA0 | 23 | middleware | MSVC runtime |
|  |  |  | 0 | 0x000000014159F080 | 25 | middleware | MSVC runtime |
| g047 | middleware | sibling | 24 | 0x000000014156DC08 | 48 | middleware | MSVC runtime |
| g040 | middleware | sibling | 25 | 0x000000014159FC64 | 17 | middleware | MSVC runtime |
| g043 | middleware | sibling | 28 | 0x0000000141582E5C | 29 | middleware | MSVC runtime |
| g055 | middleware | sibling | 48 | 0x0000000141595F54 | 32 | middleware | MSVC runtime |
