# Protobuf twin pipeline (chat 2r-cx7a, 2026-12-20)

Most `clone_port.py --list` entries left are protoc 2.6 `MergePartialFromCodedStream` readers whose verified twin
calls its accessors as members (`GetChild()`, `mutable_fieldN()`) of a class with the twin's markers. The port keeps
those markers, so the compare stops at `X::mutable_field1 is marked A but the original uses B`.

    contrib/pbtwin/pbtwin.sh <VA> [<VA> ...]     # with IBLIS_CHAT set and the VAs claimed by this chat

For each VA: brief, clone_port, then for every mis-marked accessor `fixpb2.py` declares the real one from
build/registry.json (free function or member, its verified prototype), calls it through casts, declares the reader
with its verified prototype, and renames the class to `Object_<VA>`. When clone_port gives no draft because the
twin reuses one reader for two fields, it falls back to `pbgen2.py <VA> acc1 reader1 acc2 reader2` (the two-message
shape of 0x14125B530). It prints the scratch status; run match.py without --scratch and submit the EQUAL ones.
26 of 26 such twins matched this way on 2026-12-20. Readers with a string field too (505 bytes): take
queue/matched/141214E70's source and swap in pbgen2's two calls (see 0x1411FF7D0, 0x1411B93B0).
