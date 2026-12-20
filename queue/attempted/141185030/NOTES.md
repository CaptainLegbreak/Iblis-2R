
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:40:16

# 0x141185030

Protobuf ByteSizeLong: two 32-bit varints (+0x18, +0x1C), one 64-bit varint (+0x20), unknown fields at +8, cached size at +0x14. best.cpp has the right logic and instruction order.

What's left: the original keeps the total in r8 and the message in r9 across the calls to 0x140A6BCC0 and 0x140A6CFB0, so it needs no saved registers. That is LTCG knowing those callees leave r8/r9 alone. Our separate compile has to use rbx/rdi with a save, which makes us 3 bytes shorter and shifts everything. Source can't fix this.
