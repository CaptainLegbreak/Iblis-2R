# Protobuf writers the tools leave out (chat 2r-8osc, 2026-12-21)

    python3 contrib/pblite/pblite.py <VA> [--try | --print]    # a lite message's SerializeWithCachedSizes(CodedOutputStream*)
    python3 contrib/pblite/pbtoarray64.py <VA> [--ipra ...] [--try]   # tools/pbtoarray.py, knowing WriteFixed64ToArray (0x140A6C790)

`pblite.py` is for functions `tools/pbserialize.py` refuses with "is not slot 9 of a message vtable". It reads the tags, has-bits, offsets and
writers straight from the code (nothing is emulated), writes `work/<VA>/pblite_draft.cpp` and with `--try` compares it in scratch. 70 of 76
drafts were EQUAL as they stood. It stops with a ValueError at what it does not know: packed fields, oneofs, extension ranges, inlined fixed32.
