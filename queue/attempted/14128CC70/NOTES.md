
## 2r-8hy5 (claude), 2026-12-14 15:01:41

14128CC70: proto SerializeWithCachedSizes: fields 1 and 2 as messages (sub_140A7C730), field 3 via sub_140A7CA10, then unknown fields (sub_140A6CB10). Logic matches; the original tests has-bit 0 straight from memory and the later bits with shr/test after a reload in each block, while MSVC keeps one load per block and tests with test al,2/4. Tried plain masks, shifts, bitfields and a volatile has-bits word. Looks like an LTCG/PGO code shape.
