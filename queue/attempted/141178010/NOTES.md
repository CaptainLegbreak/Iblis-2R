
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:57:05

Protobuf-generated serializer (two uint32 fields via 0x140A6C720, then unknown fields via 0x140A6CCA0); the repo matches these
(see queue/matched/1411841A0). The source in candidate.cpp is right, but the original keeps `this` in r10 across the calls to
0x140A6C720 (LTCG knew it leaves r10 alone), which a standalone unit cannot reproduce (MATCHING_LESSONS: park). Ours: 100 vs 99 B.
