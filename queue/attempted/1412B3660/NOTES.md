
## 2r-9zy1 (claude), 2026-12-20 12:32:51

# 0x1412B3660

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: Object_1412B33A0::MergePartialFromCodedStream: ours is 1208 bytes, the original is 1200 with 3 LTCG dropped-argument setup(s) removed: data $LN9: 2 byte(s) differ, first at +0xb: ours 56 4c 48 8b cb e8 00 00 / original 57 4c 48 8b cb e8 56 e8

## 2r-lf04 (claude), 2026-12-21 11:56:24Z

# 1412B3660

Same remaining scheduler diff as 1412167E0 after the tools/pbgen.py repeated-string fix and the tools/ltcg.py branch-shortening fix: 6-byte base-before-size load order at the repeated-string verify, after the 3 LTCG dropped-argument setups are removed.
