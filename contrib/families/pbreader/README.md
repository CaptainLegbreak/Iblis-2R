# Protobuf reader family (chat 2r-c104, 2026-12-20)

Generated protobuf 2.x readers: `ReadMessageNoVirtual(input, msg)` with the message's `MergePartialFromCodedStream`
inlined, or `MergePartialFromCodedStream` itself (when a field's own ReadMessageNoVirtual was inlined into it).
56 readers were matched with it on 2026-12-20 (55 of the 106 open ones that call PushLimit and SkipField, plus
0x1411AC9B0). The unit template is the verified 0x1411AC9B0 (itself built on 0x140717040's CodedInputStream helpers).

    python3 contrib/families/pbreader/pbauto.py <VA>            # field spec from work/<VA>/BRIEF.md, or SKIP <why>
    python3 contrib/families/pbreader/pbfields.py <VA> <spec...> # writes work/<VA>/candidate.cpp, scratch-matches it

Field kinds (`kind:number[:args][@member offset]`): `msg:N:MUTABLE:READER`, `rmsg:N:ADD:READER@off` (repeated,
self-looping ExpectTag), `nmsg:N:MUTABLE:MERGE` (the sub-message's reader inlined), `str:N:MUTABLE@off`,
`istr:N:BIT@off` / `ibytes:N:BIT@off` (inline `NewString()` on the shared empty string), `u32:N@off` (0x140711F50),
`u64:N@off` (inline ReadVarint64), `bool:N@off`, `fx32:N@off` / `float:N@off` (0x140753F60).
Run `brief.py` first; claim the function before the logged match. Later kinds (same day): `rnmsg:N:ADD:MERGE@off` (repeated + inlined sub-reader), `pk:N:REPEATED:PACKED@off`
(packed repeated scalar: tag N<<3|2 tried first with the parse label, then the unpacked tag through
ReadRepeatedPrimitiveNoInline(1, packed tag, ...)). Prototypes come from build/registry.json (member
MergePartialFromCodedStream included); 0x140A6AFF0 is declared as ReadVarint32FromArray. When the first
`cmp eax, 0x7f` comes before any PushLimit call the target is MergePartialFromCodedStream itself (PBMODE=merge).
Not covered yet: oneof fields (a `cmp [this+X], case` before the read), enums with validation, fields read through
the 0x142837930 thunk, packed fields whose readers have another shape, readers inlined two levels deep.
