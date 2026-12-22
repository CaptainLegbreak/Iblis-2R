
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:03:19Z

# 0x1413F8080 (lane 2, 2r-s48u)
make_shared of a protobuf 2.x message (0x70 bytes, vtable 0x141810438: four 8-byte fields at +0x38..+0x50 and
three strings at +0x58..+0x68 set to the shared empty string). Built from verified sibling 0x1413E2EF0.
Instructions and order match; 17 bytes differ only by rsi/rdi: the original keeps the result pointer in rdi
(pushed) and the zero in rsi (saved in the home slot), ours the other way round.
Tried: result fields in either order, aggregate init, memset of the four fields (worse, 216 bytes).
