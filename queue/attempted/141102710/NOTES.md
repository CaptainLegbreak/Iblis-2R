
## 2r-8osc (claude), 2026-12-22 01:22:22Z

Drafted by tools/pbtoarray.py in all its modes (plain, --own, --ipra, --helpers); none is EQUAL.
Last result: Message_141102710::SerializeWithCachedSizesToArray+0x8e: google::protobuf::internal::?A0x6f3e9b6b::WriteMessage_14110C6A0 is marked 0x14110c6a0 but the original uses 0x184a42d4d
The fields, tags and sizes the tool reads look right; compare the draft kept as best.cpp for the inlined or called helpers.

## 2r-9zy1 (claude), 2026-12-22 02:42:34Z

# 0x141102710

Draft from the protobuf generators or a port; what each gave:
- array: DIFF Message_141102AB0::SerializeWithCachedSizesToArray+0x8e: WriteMessageNoVirtualToArray is marked 0x14110c6a0 but the original uses 0x184a42d4d with 1 LTCG dropped-argument setup(s) removed: Message_141102AB0::SerializeWithCachedSizesToArray: 2 byte(s) differ, first at +0x308: ours 42 0f b6 4c 08 ff 4
- plain: NODRAFT no cached size
- array-helpers: DIFF Message_141102AB0::SerializeWithCachedSizesToArray+0x8e: google::protobuf::internal::?A0x6f3e9b6b::WriteMessage_14110C6A0 is marked 0x14110c6a0 but the original uses 0x184a42d4d with 1 LTCG dropped-argument setup(s) removed: Message_141102AB0::SerializeWithCachedSizesToArray: 2 byte(s) differ, first
- array-ipra: DIFF Message_141102AB0::SerializeWithCachedSizesToArray+0x8e: google::protobuf::internal::?A0x6f3e9b6b::WriteMessage_14110C6A0 is marked 0x14110c6a0 but the original uses 0x184a42d4d with 1 LTCG dropped-argument setup(s) removed: ?A0x6f3e9b6b::Serialize_1410FB7E0+0x38: google::protobuf::internal::?A0x6f3
- array-own: DIFF Message_141102710::SerializeWithCachedSizesToArray+0x8e: WriteMessageNoVirtualToArray is marked 0x14110c6a0 but the original uses 0x184a42d4d with 1 LTCG dropped-argument setup(s) removed: Message_141102710::SerializeWithCachedSizesToArray: 2 byte(s) differ, first at +0x308: ours 42 0f b6 4c 08 ff 4
- array-own-helpers: DIFF Message_141102710::SerializeWithCachedSizesToArray+0x8e: google::protobuf::internal::?A0x6f3e9b6b::WriteMessage_14110C6A0 is marked 0x14110c6a0 but the original uses 0x184a42d4d with 1 LTCG dropped-argument setup(s) removed: Message_141102710::SerializeWithCachedSizesToArray: 2 byte(s) differ, first
- ipra: NODRAFT no cached size
- helpers: NODRAFT no cached size
- force: NODRAFT no cached size
- force-ipra: NODRAFT no cached size
- ipra-noreload: NODRAFT no cached size
- force-helpers: NODRAFT no cached size
- nolocal: NODRAFT no cached size
- pbsize: NODRAFT field field_18: type message not covered
