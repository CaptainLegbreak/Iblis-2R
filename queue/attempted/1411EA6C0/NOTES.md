
## 2r-8osc (claude), 2026-12-22 01:24:32Z

Drafted by tools/pbdecode.py in all its modes (plain, --own, --ipra, --helpers); none is EQUAL.
Last result: Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03
The fields, tags and sizes the tool reads look right; compare the draft kept as best.cpp for the inlined or called helpers.

## 2r-9zy1 (claude), 2026-12-22 02:48:21Z

# 0x1411EA6C0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- plain: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- array-helpers: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-ipra: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-own: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- ipra: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- helpers: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force-ipra: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force-helpers: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- pbsize: NODRAFT no class for the parser 0x1411E91A0: call at 0x14126DDC4 to 0x1411EB960: a field kind pbgen does not know yet

## 2r-9zy1 (claude), 2026-12-22 03:17:20Z

# 0x1411EA6C0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- plain: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- array-helpers: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-ipra: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-own: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x1411EA6C0 shows what its message is
- ipra: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- helpers: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force-ipra: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- force-helpers: DIFF Message_1411EA6C0::ByteSize: 4 byte(s) differ, first at +0x20b: ours 42 8d 04 03 8d 59 01 03 / original 41 8d 04 18 8d 59 01 03 
- pbsize: NODRAFT no class for the parser 0x1411E91A0: call at 0x14126DDC4 to 0x1411EB960: a field kind pbgen does not know yet
