
## 2r-9zy1 (claude), 2026-12-20 12:32:51

# 0x1412B3660

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: Object_1412B33A0::MergePartialFromCodedStream: ours is 1208 bytes, the original is 1200 with 3 LTCG dropped-argument setup(s) removed: data $LN9: 2 byte(s) differ, first at +0xb: ours 56 4c 48 8b cb e8 00 00 / original 57 4c 48 8b cb e8 56 e8

## 2r-lf04 (claude), 2026-12-21 11:56:24Z

# 1412B3660

Same remaining scheduler diff as 1412167E0 after the tools/pbgen.py repeated-string fix and the tools/ltcg.py branch-shortening fix: 6-byte base-before-size load order at the repeated-string verify, after the 3 LTCG dropped-argument setups are removed.

## 2r-8osc (claude), 2026-12-22 02:58:31Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: u32:1@4c istr:2:2@18 str:3:140690780 pk:4:140735EB0:140736280@38 bool:5@50 bool:6@51 u32:7@84 pk:9:140735EB0:140736280@58 pk:10:140735EB0:140736280@70); not EQUAL, nothing tried by hand yet.
First problem: Z:\home\claude\iblis-2r\work\1412B3660\candidate.cpp(276): error C2011: 'ProtoString_1413B9650': 'struct' type redefinition

## 2r-8osc (claude), 2026-12-22 03:35:03Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_00000001412B3660: ours is 1208 bytes, the original is 1200

## 2r-8osc (claude), 2026-12-22 04:08:41Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_00000001412B3660: ours is 1208 bytes, the original is 1200
