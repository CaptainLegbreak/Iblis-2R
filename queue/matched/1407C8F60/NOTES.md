Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

EQUAL: 156 bytes and three unwind entries. Copies a range of 200-byte records, invoking the real Payload_14025E1B0 constructor for the 184-byte prefix and copying three integers and three booleans. std::uninitialized_copy reproduces the original destination/source delta and compact field stores; a manual loop was 180 bytes. Canonical callee name and signature are retained.
