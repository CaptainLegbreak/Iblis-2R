
## 2r-8hy5 (claude), 2026-12-14 13:31:02

1412BED30: protobuf serializer for three optional bool fields (has-bits 1, 2, 4; values at +0x18..+0x1A) via
sub_14071CC80, then unknown fields via sub_140A6CCA0. The original keeps `this` in r10 across the calls (LTCG knew
the writer leaves r10 alone) and needs no saved register; a standalone unit cannot reproduce that
(docs/MATCHING_LESSONS.md, value kept in r10/r11 across a call). Same family as the serializers kept in r8.
