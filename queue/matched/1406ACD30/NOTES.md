# 0x1406ACD30 ReadMessageNoVirtual<T> for a one-uint64 message (protobuf 2.6)

Same inline set as 0x14110A390 (see its NOTES), with field 1 a uint64 varint
(tag 8, ReadVarint64 inlined, slow path 0x1409F1520 straight into the field).

candidate is equal except one spot: after the length read's slow call
(0x1409F1520) the original normalises the bool with
`test al,al / je L / mov al,1 / L: test al,al`; ours goes straight to the
second test (487 vs 489 bytes). This is the same blocker as 0x14110A390.
Tried: the 2.6.1 ReadVarint32Slow body inline (own uint64 result,
`if (!F) return false; *value = r; return true;`), conditional store in the
fallback, value passed straight to the array decoder. All worse or same.
Once the normalisation is solved (or the compare tool learns it), both
functions and the other ReadMessage instantiations should match.
