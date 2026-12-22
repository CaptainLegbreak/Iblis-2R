# Protobuf writers the tools leave out (chat 2r-8osc, 2026-12-21)

    python3 contrib/pblite/pblite.py <VA> [--try | --print]    # a lite message's SerializeWithCachedSizes(CodedOutputStream*)
    python3 contrib/pblite/pbtoarray64.py <VA> [--ipra ...] [--try]   # tools/pbtoarray.py, knowing WriteFixed64ToArray (0x140A6C790)

`pblite.py` is for functions `tools/pbserialize.py` refuses with "is not slot 9 of a message vtable". It reads the tags, has-bits, offsets and
writers straight from the code (nothing is emulated), writes `work/<VA>/pblite_draft.cpp` and with `--try` compares it in scratch. 70 of 76
drafts were EQUAL as they stood. It stops with a ValueError at what it does not know: packed fields, oneofs, extension ranges, inlined fixed32.

    python3 contrib/pblite/pbparse.py <VA> [--force | --noltcg | --lite2] [--try | --print]    # MergePartialFromCodedStream

`pbparse.py` drafts parsers, regular and lite, alone or inside their own ReadMessageNoVirtual, in protoc 2.6.1's form with the headers in
`Source/Include/google/protobuf`. It knows inline `new`, sub-readers called or inlined, packed/unpacked pairs, enums, floats and doubles,
extension ranges and oneof scalars whose clear is called. Try the modes in this order: none; `--force` (several inlined sub-messages: the
varint and limit functions are inlined at each); `--noltcg`; `--lite2` (another stack layout of the unknown-field stream).
Not covered: oneofs cleared inline, enums in lite messages, repeated sint64. Known misses: the check of a repeated string (0x141293970).
