
## 2r-8hy5 (claude), 2026-12-14 02:01:37

# 0x14140D320 released

Protobuf ByteSize: an optional string field (has-bit 0, via 0x140A6BCC0) plus a repeated sub-message field (elements at +0x40, count at +0x48, each sized by 0x1413F6E80). Then it adds +0x10 and stores the cached size at +0x34.
The has-bit test is `test dl,dl; setne al; test dl,al` (an LTCG-merged has-any-bits guard) with shrink-wrapped r14. Same LTCG ByteSize family as 0x1412AC3E0 and 0x1413C7490.
