# wide4 twin groups

Generated: 2026-12-23T08:34:48Z  
Origin/main: `2b54987223897584985a73eaffb7f8204a221d30`  
Method: wide4 twin scan: disassembly shape signature (stack frame size, loop count, basic block count, callee kind sequence with wildcard callee addresses, immediate constant buckets, record-offset buckets, rip-ref buckets); one group per shared signature with size spread <= 96 bytes, kept when at least one member is matched and at least one member is open (not matched, not in queue/attempted/submitted/claimed/untried); verdict sibling vs one-shape; tagged target/middleware

- candidates: 46475 (35476 matched, 10999 open)
- groups: 139 (sibling 124, one-shape 15)
- class: target 38, middleware 101
- matched-open pairs: 2989
- tags: dense_library_run=2, fmod_null_getter=16, freetype_1409=10, library_module=36, protobuf_repeated_string=52, ucrt_vcruntime_thunk=16

Members: `VA(size,side)`, side M = matched skeleton, O = open. Sibling groups come first.

| Group | Members | Sizes | Verdict | Target or middleware | Signals |
|---|---|---|---|---|---|
| g001 | 140B23040(16,M), 14116A2F0(17,O) | 16-17 | sibling | target | - |
| g002 | 141088180(16,M), 1408B6BB0(17,M), 140AEF550(17,M), 14111A3C0(17,M), 14111B8B0(17,M), 141102280(18,M), 14116DB00(18,O), 1404C2330(21,M), 140D33840(21,M), 14150EF80(21,M) | 16-21 | sibling | target | - |
| g003 | 140620010(16,M), 1407FFFA0(17,M), 140F66BB0(17,M), 1406DC550(19,M), 141082570(20,M), 14061D930(21,M), 140C606D0(21,M), 14100CEF0(21,M), 141017090(21,M), 14116A1E0(22,O), +2 more | 16-35 | sibling | target | - |
| g004 | 140832D60(16,M), 141466E80(18,O), 140B762E0(36,M) | 16-36 | sibling | target | - |
| g005 | 140442A90(16,M), 1408C5F30(16,M), 140406270(17,M), 1414678A0(17,O), 140FE4E30(18,M), 1414FA9B0(52,M), 1414FA9F0(52,M) | 16-52 | sibling | target | - |
| g006 | 140ACE2F0(22,M), 140AEBF20(22,M), 140B273D0(23,M), 140809040(29,M), 140BEA6D0(29,M), 140E36CF0(29,M), 140E2D270(39,O), 141390860(44,M) | 22-44 | sibling | target | - |
| g007 | 14006C580(23,M), 14006C750(23,M), 1414662C0(27,O) | 23-27 | sibling | target | - |
| g008 | 141038850(23,M), 141005B00(25,M), 140B17620(38,M), 140B17650(38,M), 14149ABD0(69,O) | 23-69 | sibling | target | - |
| g009 | 1400A7C80(28,M), 140F823C0(29,M), 1401F3A40(32,M), 140B19140(32,M), 1411339F0(32,O), 140B190D0(47,M), 140B19100(63,M), 140B2F160(63,M) | 28-63 | sibling | target | - |
| g010 | 14002D590(31,M), 14002EEA0(31,M), 14002F480(31,M), 14002FE50(31,M), 140032BA0(31,M), 140054920(31,M), 140054A60(31,M), 140054A80(31,M), 14153D030(39,O) | 31-39 | sibling | target | - |
| g011 | 141158F90(35,O), 140DB1910(57,M) | 35-57 | sibling | target | - |
| g012 | 140CC8480(59,M), 14112EA20(59,O) | 59-59 | sibling | target | - |
| g013 | 140FA7060(64,M), 14149A0A0(68,O) | 64-68 | sibling | target | - |
| g014 | 140238010(68,M), 14153D4F0(68,O) | 68-68 | sibling | target | - |
| g015 | 140161930(94,M), 14112E0C0(94,O) | 94-94 | sibling | target | - |
| g016 | 140754700(101,M), 1411754E0(101,M), 1411CD000(101,M), 1411CED30(101,M), 1411D29C0(101,M), 1411DAC10(101,M), 141278D90(101,M), 1412879C0(101,M), 14071A710(102,M), 140729E70(102,M), +53 more | 101-104 | sibling | target | - |
| g017 | 141137420(110,O), 141102890(112,M) | 110-112 | sibling | target | - |
| g018 | 141459540(113,O), 140548190(114,M) | 113-114 | sibling | target | - |
| g019 | 140086120(126,M), 140095600(126,M), 140097CE0(126,M), 140097D60(126,M), 140097DE0(126,M), 14057E9E0(126,M), 1405BBE10(126,M), 1405BBE90(126,M), 140A1E360(126,M), 140CB0100(126,M), +5 more | 126-126 | sibling | target | - |
| g020 | 140167830(128,M), 14112E340(128,O) | 128-128 | sibling | target | - |
| g021 | 141159750(129,O), 1413773F0(129,M) | 129-129 | sibling | target | - |
| g022 | 140078720(133,M), 140C35770(133,M), 140C60AA0(133,M), 140D69300(133,M), 141103660(133,M), 1411705B0(133,M), 141171420(133,M), 1411714B0(133,M), 1411DC6A0(133,M), 14127B640(133,M), +23 more | 133-134 | sibling | target | - |
| g023 | 1413E3C70(140,M), 1413E3D10(140,M), 1413E3EF0(140,M), 1413F8280(140,M), 1413FE970(140,M), 14145AFD0(172,O) | 140-172 | sibling | target | - |
| g024 | 14005CB40(153,M), 1411366A0(153,O) | 153-153 | sibling | target | - |
| g025 | 1403595A0(161,M), 1405D93C0(161,M), 1407BC7E0(161,M), 14116B020(161,O), 141384610(161,M), 1414F2370(161,M) | 161-161 | sibling | target | - |
| g026 | 14113B630(167,M), 14113B6E0(167,M), 141164D00(167,O) | 167-167 | sibling | target | - |
| g027 | 140AE2230(185,O), 1414341B0(196,M) | 185-196 | sibling | target | - |
| g028 | 140D70FB0(188,M), 1407133C0(189,M), 1411291E0(189,O), 141199F70(189,M), 14119A030(189,M) | 188-189 | sibling | target | - |
| g029 | 1410F6CA0(207,M), 1410F6FD0(207,M), 141135370(207,O), 141145FA0(207,M) | 207-207 | sibling | target | - |
| g030 | 1410F40C0(215,M), 141136D90(215,O) | 215-215 | sibling | target | - |
| g031 | 14144A550(313,O), 1413988A0(316,M) | 313-316 | sibling | target | - |
| g032 | 14110C450(422,M), 141136F90(422,O), 141382870(422,M), 1414E3810(422,M) | 422-422 | sibling | target | - |
| g033 | 1410ECA30(470,M), 14116CD30(470,O) | 470-470 | sibling | target | - |
| g034 | 1410310C0(1013,O), 141030830(1020,M), 1410318D0(1020,M) | 1013-1020 | sibling | target | - |
| g035 | 140DB40C0(16,M), 140DBF420(16,O) | 16-16 | sibling | middleware | fmod_null_getter |
| g036 | 1403C4030(16,M), 1405C0F90(16,M), 1407E9260(16,M), 1407EC3A0(16,M), 140FA7050(16,M), 141593034(16,M), 1403FD9A0(17,M), 140ED6200(19,M), 14156E750(19,O), 140B3D430(20,M), +7 more | 16-28 | sibling | middleware | ucrt_vcruntime_thunk |
| g037 | 140390C20(16,M), 14156E494(16,M), 140083790(17,M), 141588E34(18,M), 140AE2470(19,M), 140AE2780(19,M), 140DDE540(19,M), 140EA5CF0(19,M), 1414F4340(19,M), 141598BD0(20,M), +21 more | 16-39 | sibling | middleware | freetype_1409, ucrt_vcruntime_thunk, fmod_null_getter |
| g038 | 140AE9CA0(17,M), 140DE12B0(17,O) | 17-17 | sibling | middleware | fmod_null_getter |
| g039 | 140DC75D0(17,O), 141102460(18,M), 141159620(18,O), 1402C20A0(23,M) | 17-23 | sibling | middleware | fmod_null_getter, library_module |
| g040 | 14159FC64(17,O), 1415710A8(18,M), 140ED8770(19,M), 140EDA570(19,M), 1407E9B60(24,M), 1407C0880(42,M) | 17-42 | sibling | middleware | ucrt_vcruntime_thunk |
| g041 | 140AF35D0(20,M), 140DE0FB0(30,O) | 20-30 | sibling | middleware | fmod_null_getter |
| g042 | 14033F2D0(22,M), 140FE44B0(23,M), 140FE47E0(23,M), 140FE4C70(23,M), 140FE6850(23,M), 140FE7050(23,M), 140FE7850(23,M), 140FE7FD0(23,M), 140FE8760(23,M), 140FE8EE0(23,M), +16 more | 22-33 | sibling | middleware | ucrt_vcruntime_thunk |
| g043 | 14033EE30(22,M), 1409DB720(22,M), 1409DB740(22,M), 140ACE2D0(22,M), 140BABB10(22,M), 140416020(27,M), 140416040(27,M), 14033D710(28,M), 14033DD30(28,M), 14033DD50(28,M), +14 more | 22-50 | sibling | middleware | freetype_1409, ucrt_vcruntime_thunk |
| g044 | 14005F2E0(23,M), 14006C9D0(23,M), 14008E2D0(23,M), 14008E3A0(23,M), 14008EA40(23,M), 1400DD500(23,M), 14016FC70(23,M), 1402A5FC0(23,M), 1404D55E0(23,M), 140643030(23,M), +21 more | 23-27 | sibling | middleware | freetype_1409 |
| g045 | 140B29670(23,M), 140DB5B00(33,O), 14046B2B0(34,M) | 23-34 | sibling | middleware | fmod_null_getter |
| g046 | 141570D4C(24,O), 141570D64(24,O), 1413911B0(26,M), 140AEED90(27,M), 140B6DA60(28,M), 1414FAA90(30,M), 141580F48(46,O) | 24-46 | sibling | middleware | ucrt_vcruntime_thunk, library_module |
| g047 | 1415485F8(24,M), 140BD0500(29,M), 14156DC08(48,O) | 24-48 | sibling | middleware | ucrt_vcruntime_thunk, library_module |
| g048 | 14007A290(25,M), 141571D88(25,O) | 25-25 | sibling | middleware | ucrt_vcruntime_thunk |
| g049 | 141453690(25,M), 1414566C0(28,M), 140DA87F0(40,O) | 25-40 | sibling | middleware | fmod_null_getter, library_module |
| g050 | 140F070F0(27,M), 140F07240(27,M), 140F07290(27,M), 140F7FF20(27,M), 140CBA560(31,M), 14159FC44(31,O), 140855090(35,M) | 27-35 | sibling | middleware | ucrt_vcruntime_thunk |
| g051 | 1409B56E0(28,M), 141395D90(28,M), 141395DB0(28,M), 14149A2D0(28,O), 140A43EC0(31,M) | 28-31 | sibling | middleware | freetype_1409 |
| g052 | 141003AD0(29,M), 140DC4310(41,O) | 29-41 | sibling | middleware | fmod_null_getter |
| g053 | 1414FBA60(30,M), 14156496C(34,O) | 30-34 | sibling | middleware | ucrt_vcruntime_thunk |
| g054 | 1415A5510(32,O), 1415A5530(32,M), 1415A55E8(32,M) | 32-32 | sibling | middleware | ucrt_vcruntime_thunk |
| g055 | 141595F54(32,O), 140DE9860(36,M), 140393720(80,M) | 32-80 | sibling | middleware | ucrt_vcruntime_thunk |
| g056 | 140DA36C0(33,O), 140DE9E80(33,M) | 33-33 | sibling | middleware | fmod_null_getter |
| g057 | 1400DD4D0(40,M), 1403DFE20(40,M), 1404B7B60(40,M), 1404D5C50(40,M), 1404D5F10(40,M), 1405FD430(40,M), 1407CFFE0(40,M), 1409295D0(40,M), 140929610(40,M), 140929650(40,M), +30 more | 40-40 | sibling | middleware | freetype_1409, library_module |
| g058 | 14157044C(42,O), 140F07210(46,M), 140F07260(46,M), 140F072B0(46,M), 140F7FEF0(46,M), 140F9C150(46,M) | 42-46 | sibling | middleware | ucrt_vcruntime_thunk |
| g059 | 141551024(43,M), 14156EA98(43,O) | 43-43 | sibling | middleware | ucrt_vcruntime_thunk |
| g060 | 141453170(55,M), 141448EF0(58,M), 1414491F0(58,M), 141449320(58,M), 141451DC0(58,M), 141455160(58,M), 14145FB30(58,M), 14145FE30(58,M), 14145FFF0(58,M), 141460280(58,M), +11 more | 55-58 | sibling | middleware | library_module |
| g061 | 1405C5FD0(57,M), 1405C6010(57,M), 1405C6170(57,M), 1405C61B0(57,M), 140847C60(57,M), 140847CA0(57,M), 1404D5550(58,M), 1404D57C0(58,M), 140C80EF0(58,M), 140D37600(58,M), +18 more | 57-59 | sibling | middleware | library_module |
| g062 | 140B18E60(60,M), 140B19000(60,M), 1415303E0(60,M), 141547104(60,M), 141547158(60,M), 1415471DC(60,M), 141547260(60,M), 14154729C(60,M), 141547F04(65,O) | 60-65 | sibling | middleware | ucrt_vcruntime_thunk |
| g063 | 14008E3D0(73,M), 14008E420(73,M), 14008E670(73,M), 14008E6C0(73,M), 140C80720(86,M), 141159560(86,O), 1411595C0(86,O), 140C80960(87,M), 14113B000(87,M), 14113B060(87,M), +1 more | 73-87 | sibling | middleware | library_module |
| g064 | 140DAFD60(77,M), 140DBF430(77,O), 140DC79F0(77,O) | 77-77 | sibling | middleware | fmod_null_getter, library_module |
| g065 | 14005D740(82,M), 1400784A0(82,M), 1400874E0(82,M), 1400D4EA0(82,M), 1402380E0(82,M), 140307EE0(82,M), 140322CB0(82,M), 140326980(82,M), 1404EE4C0(82,M), 1404EECC0(82,M), +82 more | 82-82 | sibling | middleware | freetype_1409, fmod_null_getter, library_module |
| g066 | 14153D540(85,O), 14153D5A0(85,O), 14144F4E0(87,M) | 85-87 | sibling | middleware | library_module |
| g067 | 1400DD530(91,M), 140DD92B0(91,O) | 91-91 | sibling | middleware | fmod_null_getter |
| g068 | 140931D70(99,M), 140C17E10(99,M), 141147D50(99,M), 141158740(99,O), 141500A70(99,M) | 99-99 | sibling | middleware | freetype_1409 |
| g069 | 140932B30(99,M), 140C17F60(99,M), 140CF2D80(99,M), 141147F90(99,M), 141158910(99,O), 141500AE0(99,M) | 99-99 | sibling | middleware | freetype_1409 |
| g070 | 140E5BE80(101,O), 140E5FFD0(101,M), 140E60310(101,O) | 101-101 | sibling | middleware | library_module |
| g071 | 140A98A10(104,O), 141177DB0(104,M), 141178430(104,M), 14126AE10(104,M), 141276620(104,M), 141293F20(104,M), 1412C3910(104,M) | 104-104 | sibling | middleware | protobuf_repeated_string |
| g072 | 140322D10(107,M), 140322D80(107,M), 140326D80(107,M), 140AC1380(107,O), 140B0D4B0(107,O), 140B0D660(107,O) | 107-107 | sibling | middleware | library_module |
| g073 | 1407523A0(108,M), 1411797A0(108,M), 141181E50(108,M), 141184D00(108,M), 141291320(108,M), 14072FB00(109,M), 141181710(109,M), 1411CD460(109,M), 1411E20E0(109,M), 1411E7F90(109,M), +72 more | 108-112 | sibling | middleware | protobuf_repeated_string, library_module |
| g074 | 1408F3960(118,M), 140A91800(118,O) | 118-118 | sibling | middleware | protobuf_repeated_string |
| g075 | 1412549E0(121,M), 140A9CF00(122,O), 140A9E920(122,O) | 121-122 | sibling | middleware | protobuf_repeated_string, library_module |
| g076 | 140A7E270(122,O), 140C82A50(122,M) | 122-122 | sibling | middleware | protobuf_repeated_string |
| g077 | 1407C35C0(124,M), 140A90BF0(124,O) | 124-124 | sibling | middleware | protobuf_repeated_string |
| g078 | 141467820(124,O), 14149BD00(124,O), 1414B68F0(124,M) | 124-124 | sibling | middleware | library_module |
| g079 | 14074C790(126,M), 140819790(126,M), 14081BBE0(126,M), 140A9BD60(126,O), 140D67CB0(126,M), 141182E30(126,M), 1411BD0C0(126,M), 1411BDAA0(126,M), 1411C4300(126,M), 1411CF010(126,M), +7 more | 126-126 | sibling | middleware | protobuf_repeated_string |
| g080 | 140AA1060(130,O), 140AA2CF0(130,O), 140AA3710(130,O), 140AA4070(130,O), 140AA4950(130,O), 1411A7B30(130,M), 1411C36A0(130,M), 141298550(130,M) | 130-130 | sibling | middleware | protobuf_repeated_string, library_module |
| g081 | 14081A840(130,M), 140AA5030(130,O), 14073EEA0(133,M), 14118A5D0(133,M), 14119D630(133,M), 1411B8F40(133,M), 1411D1470(133,M), 14126ABA0(133,M), 141279160(133,M), 14072D4E0(134,M), +12 more | 130-134 | sibling | middleware | protobuf_repeated_string |
| g082 | 140B29B70(133,M), 14097C7D0(134,M), 140A8FBE0(134,O) | 133-134 | sibling | middleware | freetype_1409, protobuf_repeated_string |
| g083 | 1407122B0(138,M), 140714010(138,M), 140718E00(138,M), 14071A020(138,M), 14071D030(138,M), 14071EF70(138,M), 14071FF70(138,M), 140721190(138,M), 140722210(138,M), 140725B20(138,M), +125 more | 138-138 | sibling | middleware | protobuf_repeated_string, library_module |
| g084 | 140D7DDD0(138,M), 1412207C0(138,M), 1407303B0(139,M), 1414658A0(140,O), 141465AA0(140,O), 141465B70(140,O) | 138-140 | sibling | middleware | library_module |
| g085 | 14071D6D0(138,M), 14073D880(140,M), 140A9EB90(142,O), 141226FC0(142,M), 1412A7250(142,M) | 138-142 | sibling | middleware | protobuf_repeated_string |
| g086 | 1411BA4D0(138,M), 140758500(141,M), 140759710(141,M), 140A9D0C0(141,O), 1411BFEA0(141,M), 1411C1B30(141,M), 1407147A0(142,M), 1411A9690(142,M), 1411B1C10(142,M), 1411B4020(142,M), +6 more | 138-142 | sibling | middleware | protobuf_repeated_string |
| g087 | 140713BB0(139,M), 140C82CE0(148,M), 140A7E2F0(149,O) | 139-149 | sibling | middleware | protobuf_repeated_string |
| g088 | 14081AC50(142,M), 140AA5290(142,O), 141206990(142,M) | 142-142 | sibling | middleware | protobuf_repeated_string |
| g089 | 140A7E590(148,O), 1411450E0(148,M) | 148-148 | sibling | middleware | protobuf_repeated_string |
| g090 | 140326880(150,M), 1407C1EE0(150,M), 1410E7FB0(150,M), 141128F40(150,O), 14114CF40(150,O), 14114CFE0(150,O), 14112EA60(151,O), 141327A70(151,M), 141166420(159,O) | 150-159 | sibling | middleware | library_module |
| g091 | 140713320(151,M), 140A69D80(151,O) | 151-151 | sibling | middleware | protobuf_repeated_string |
| g092 | 140A96710(152,O), 140AA7D00(152,O), 1411B17F0(152,M), 141210560(152,M) | 152-152 | sibling | middleware | protobuf_repeated_string, library_module |
| g093 | 140756430(153,M), 140A9C250(153,O), 140A9DCA0(153,O), 14117F5B0(153,M), 1411C10F0(153,M), 140748DD0(154,M), 141176940(154,M) | 153-154 | sibling | middleware | protobuf_repeated_string, library_module |
| g094 | 140745510(157,M), 1411A3CB0(157,M), 141238CF0(157,M), 14124D900(157,M), 140AA6D00(158,O) | 157-158 | sibling | middleware | protobuf_repeated_string |
| g095 | 140A7E630(164,O), 140C0C330(164,M), 140C35890(164,M), 14113B790(164,M), 14113B580(167,M) | 164-167 | sibling | middleware | protobuf_repeated_string |
| g096 | 1411A2610(167,M), 141203150(168,M), 140AA5840(169,O), 14119F740(169,M), 141206FF0(170,M) | 167-170 | sibling | middleware | protobuf_repeated_string |
| g097 | 140085870(168,M), 14016E2B0(168,M), 1404F1590(168,M), 140657730(168,M), 1407D6A40(168,M), 140842990(168,M), 14084BAD0(168,M), 14088A990(168,M), 14088C750(168,M), 140C0A940(168,M), +14 more | 168-168 | sibling | middleware | library_module |
| g098 | 140A91E60(171,O), 1411918C0(171,M), 141191970(171,M), 1412703B0(171,M), 14127A5F0(171,M) | 171-171 | sibling | middleware | protobuf_repeated_string |
| g099 | 140A967B0(173,O), 140AA7DA0(173,O), 1411B1890(173,M), 141210160(173,M), 141259500(173,M), 1412B6E00(173,M) | 173-173 | sibling | middleware | protobuf_repeated_string, library_module |
| g100 | 141103810(174,M), 141129080(174,O), 141129130(174,O), 14127B500(174,M), 140713540(175,M), 14072B450(175,M) | 174-175 | sibling | middleware | library_module |
| g101 | 140AA6DA0(178,O), 1411D7FB0(178,M) | 178-178 | sibling | middleware | protobuf_repeated_string |
| g102 | 140AA9020(205,O), 140C31730(209,M), 14111FB90(209,M), 141255E60(209,M) | 205-209 | sibling | middleware | protobuf_repeated_string |
| g103 | 140A90920(215,O), 141382790(215,M) | 215-215 | sibling | middleware | protobuf_repeated_string |
| g104 | 140725700(216,M), 14075ADA0(216,M), 140A91FE0(216,O), 1411C2AC0(217,M), 14125D270(217,M) | 216-217 | sibling | middleware | protobuf_repeated_string |
| g105 | 140A920C0(217,O), 14127A510(217,M) | 217-217 | sibling | middleware | protobuf_repeated_string |
| g106 | 1407146B0(233,M), 14072D3F0(233,M), 14073EDB0(233,M), 14074A230(233,M), 14074C6A0(233,M), 1407532A0(233,M), 140756340(233,M), 140758410(233,M), 140759620(233,M), 14075B6A0(233,M), +23 more | 233-233 | sibling | middleware | protobuf_repeated_string, library_module |
| g107 | 141122570(236,M), 140AA8F30(237,O), 1411AE680(237,M), 1411B4A40(238,M) | 236-238 | sibling | middleware | protobuf_repeated_string |
| g108 | 140AA1C30(251,O), 1411A4650(251,M) | 251-251 | sibling | middleware | protobuf_repeated_string |
| g109 | 140735FB0(253,M), 140A692E0(253,M), 140A7B6B0(253,O), 140A7B7B0(253,O) | 253-253 | sibling | middleware | protobuf_repeated_string, library_module |
| g110 | 1407C3750(260,M), 1407C3980(260,M), 14139D1D0(260,M), 141451590(260,O), 1414516A0(260,O) | 260-260 | sibling | middleware | library_module |
| g111 | 140A9CFB0(261,O), 1411989D0(261,M), 1411A9580(261,M), 1411BA3C0(261,M), 141205140(261,M), 141253280(261,M), 1412A21F0(261,M) | 261-261 | sibling | middleware | protobuf_repeated_string |
| g112 | 140A98AF0(267,O), 14126AE80(267,M), 141276690(267,M) | 267-267 | sibling | middleware | protobuf_repeated_string |
| g113 | 140A9C140(270,O), 140A9DB90(270,O), 1411A3BA0(270,M), 14124D7F0(270,M) | 270-270 | sibling | middleware | protobuf_repeated_string, library_module |
| g114 | 1407130C0(282,M), 140716E00(282,M), 140716F20(282,M), 140717230(282,M), 140717350(282,M), 140717470(282,M), 140717590(282,M), 140717910(282,M), 140717A30(282,M), 140717B50(282,M), +68 more | 282-282 | sibling | middleware | protobuf_repeated_string, library_module |
| g115 | 140A9BDE0(350,O), 141182EB0(350,M) | 350-350 | sibling | middleware | protobuf_repeated_string |
| g116 | 140735B70(363,M), 140AAF3B0(363,O), 140AAF520(363,O) | 363-363 | sibling | middleware | protobuf_repeated_string, library_module |
| g117 | 140724610(378,M), 14075CFA0(378,M), 140AA8240(378,O), 14110CA40(378,M), 14118DB90(378,M), 14118DD10(378,M), 141195FA0(378,M), 1411AC440(378,M), 1411CF4F0(378,M), 141222A40(378,M), +12 more | 378-378 | sibling | middleware | protobuf_repeated_string |
| g118 | 140A9E9D0(434,O), 141176780(434,M) | 434-434 | sibling | middleware | protobuf_repeated_string |
| g119 | 1409B2B90(450,M), 140C69C30(450,M), 140D27200(450,M), 141147DC0(450,M), 141164950(450,O), 141501C00(450,M) | 450-450 | sibling | middleware | freetype_1409 |
| g120 | 14073F790(474,M), 140A9A8A0(474,O), 141197790(474,M) | 474-474 | sibling | middleware | protobuf_repeated_string |
| g121 | 140A96440(493,O), 140AA7B10(493,O), 141216F30(493,M), 141259290(493,M), 141283B80(493,M), 1412B6B90(493,M) | 493-493 | sibling | middleware | protobuf_repeated_string, library_module |
| g122 | 14073F4A0(506,M), 140AA5460(507,O), 14072DAC0(508,M), 141206B60(510,M) | 506-510 | sibling | middleware | protobuf_repeated_string |
| g123 | 140AA87F0(518,O), 1411AC5C0(518,M), 14127A150(518,M) | 518-518 | sibling | middleware | protobuf_repeated_string |
| g124 | 140AA8A00(580,O), 1411912B0(580,M) | 580-580 | sibling | middleware | protobuf_repeated_string |
| g125 | 1400C5A40(16,M), 1401BD060(16,M), 140EFEFA0(16,M), 141170330(17,M), 140AD3A50(18,M), 140E34DA0(19,M), 140E34DC0(19,M), 140B0F520(20,M), 140307F40(21,M), 140EFEF50(21,M), +10 more | 16-48 | one-shape | target | - |
| g126 | 14112EB80(17,O), 1413BB590(19,M) | 17-19 | one-shape | target | - |
| g127 | 1402E09A0(17,M), 140BEA6F0(17,M), 14088AB30(21,M), 14144A900(21,O) | 17-21 | one-shape | target | - |
| g128 | 14008EC30(140,M), 141159640(140,O) | 140-140 | one-shape | target | - |
| g129 | 140DB5740(21,O), 140DB57C0(21,O), 140DB8CB0(21,O), 140DC0090(21,O), 140DC22B0(21,O), 140DC3480(21,O), 140DC3500(21,O), 140DC8F50(21,O), 140DCA730(21,O), 140DCECB0(21,O), +11 more | 21-21 | one-shape | middleware | fmod_null_getter, library_module, dense_library_run |
| g130 | 140DADFA0(21,O), 140DB57E0(21,O), 140DB6A80(21,O), 140DB8CD0(21,O), 140DBADB0(21,O), 140DBF1B0(21,O), 140DBFF20(21,O), 140DC2040(21,O), 140DC2770(21,O), 140DC3520(21,O), +30 more | 21-22 | one-shape | middleware | fmod_null_getter, library_module, dense_library_run |
| g131 | 140F32A20(24,M), 140DFF040(27,O), 141462B30(33,O) | 24-33 | one-shape | middleware | fmod_null_getter, library_module |
| g132 | 140DBFF40(25,M), 140DCC800(34,O) | 25-34 | one-shape | middleware | fmod_null_getter, library_module |
| g133 | 141575480(70,M), 14158B8EC(70,M), 14158BAA8(70,O) | 70-70 | one-shape | middleware | ucrt_vcruntime_thunk |
| g134 | 1407180C0(124,M), 140718140(124,M), 140718340(124,M), 1407252D0(124,M), 140AA8720(124,O), 141295600(124,M) | 124-124 | one-shape | middleware | protobuf_repeated_string |
| g135 | 14074CAC0(130,M), 140A9BF40(130,O) | 130-130 | one-shape | middleware | protobuf_repeated_string |
| g136 | 140A963A0(145,O), 1411C45E0(145,M) | 145-145 | one-shape | middleware | protobuf_repeated_string |
| g137 | 1403C9A10(410,M), 140A6A830(410,O) | 410-410 | one-shape | middleware | protobuf_repeated_string |
| g138 | 140A904E0(412,O), 140D1AC40(412,M) | 412-412 | one-shape | middleware | protobuf_repeated_string |
| g139 | 140AAF210(412,O), 140D1ADE0(412,M) | 412-412 | one-shape | middleware | protobuf_repeated_string |
