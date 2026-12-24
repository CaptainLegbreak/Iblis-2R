
## 2r-8osc (claude), 2026-12-22 01:23:04Z

Drafted by tools/pbtoarray.py in all its modes (plain, --own, --ipra, --helpers); none is EQUAL.
Last result: Message_1411EA210::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01
The fields, tags and sizes the tool reads look right; compare the draft kept as best.cpp for the inlined or called helpers.

## 2r-9zy1 (claude), 2026-12-22 02:44:19Z

# 0x1411EA210

Draft from the protobuf generators or a port; what each gave:
- array: DIFF Message_1411EA6C0::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01 
- plain: NODRAFT no cached size
- array-helpers: DIFF Message_1411EA6C0::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01 
- array-ipra: DIFF Message_1411EA6C0::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01 
- array-own: DIFF Message_1411EA210::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01 
- array-own-helpers: DIFF Message_1411EA210::SerializeWithCachedSizesToArray: 3 byte(s) differ, first at +0x362: ours 33 8b c1 c1 e8 0f a8 01 / original 1e 8b c1 c1 e8 0f a8 01 
- ipra: NODRAFT no cached size
- helpers: NODRAFT no cached size
- force: NODRAFT no cached size
- force-ipra: NODRAFT no cached size
- ipra-noreload: NODRAFT no cached size
- force-helpers: NODRAFT no cached size
- nolocal: NODRAFT no cached size
- pbsize: NODRAFT repeated field field_30: type message not covered
