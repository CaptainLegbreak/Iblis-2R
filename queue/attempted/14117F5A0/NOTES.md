
## 2r-8osc (claude), 2026-12-22 01:16:37Z

Drafted by tools/pbdecode.py in all its modes (plain, --own, --ipra, --helpers); none is EQUAL.
Last result: Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38
The fields, tags and sizes the tool reads look right; compare the draft kept as best.cpp for the inlined or called helpers.

## 2r-9zy1 (claude), 2026-12-22 02:45:25Z

# 0x14117F5A0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x14117F5A0 shows what its message is
- plain: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- array-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-ipra: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- force-ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force-helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- nolocal: DIFF Message_14117F5A0::ByteSize: ours is 565 bytes, the original is 549 
- pbsize: NODRAFT no class for the parser 0x14117EB20: call at 0x141203544 to 0x141181250: a field kind pbgen does not know yet

## 2r-9zy1 (claude), 2026-12-22 03:21:37Z

# 0x14117F5A0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x14117F5A0 shows what its message is
- plain: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- array-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-ipra: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- force-ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force-helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- nolocal: DIFF Message_14117F5A0::ByteSize: ours is 565 bytes, the original is 549 
- pbsize: NODRAFT no class for the parser 0x14117EB20: call at 0x141203544 to 0x141181250: a field kind pbgen does not know yet

## 2r-9zy1 (claude), 2026-12-22 03:25:40Z

# 0x14117F5A0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x14117F5A0 shows what its message is
- plain: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- array-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-ipra: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- force-ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force-helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- nolocal: DIFF Message_14117F5A0::ByteSize: ours is 565 bytes, the original is 549 
- pbsize: NODRAFT no class for the parser 0x14117EB20: call at 0x141203544 to 0x141181250: a field kind pbgen does not know yet

## 2r-9zy1 (claude), 2026-12-22 03:30:40Z

# 0x14117F5A0

Draft from the protobuf generators or a port; what each gave:
- array: NODRAFT no caller of 0x14117F5A0 shows what its message is
- plain: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- array-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-ipra: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own: NODRAFT no caller of 0x14117F5A0 shows what its message is
- array-own-helpers: NODRAFT no caller of 0x14117F5A0 shows what its message is
- ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force: DIFF Message_14117F5A0::ByteSize+0x29: Message_14117F5A0::default_instance_ is marked 0x141d20c18 but the original uses 0x159943fcf 
- force-ipra: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- force-helpers: DIFF Message_14117F5A0::ByteSize: 30 byte(s) differ, first at +0x1d: ours 67 01 00 00 4c 8b 15 00 / original 66 01 00 00 4c 8b 15 38 
- nolocal: DIFF Message_14117F5A0::ByteSize: ours is 565 bytes, the original is 549 
- pbsize: NODRAFT no class for the parser 0x14117EB20: call at 0x141203544 to 0x141181250: a field kind pbgen does not know yet
