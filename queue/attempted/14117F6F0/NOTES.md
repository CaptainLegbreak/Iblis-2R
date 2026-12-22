
## 2r-8osc (claude), 2026-12-22 02:57:25Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: istr:3:1@18 u32:4@20 u32:5@24 bool:6@38 bool:7@39 pk:8:14118FD40:141191F30@28 bool:9@3a bool:10@3b); not EQUAL, nothing tried by hand yet.
First problem: data $LN44+0x76: sub_0000000141191F30 is marked 0x141191f30 but the original uses 0x14117f9d5

## 2r-8osc (claude), 2026-12-22 03:31:19Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: data $LN9: 3 byte(s) differ, first at +0x5: ours 67 03 00 00 83 4f 10 01 / original 64 03 00 00 83 4f 10 01

## 2r-8osc (claude), 2026-12-22 03:52:02Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: data $LN9: 3 byte(s) differ, first at +0x5: ours 67 03 00 00 83 4f 10 01 / original 64 03 00 00 83 4f 10 01
