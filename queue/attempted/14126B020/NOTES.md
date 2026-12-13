
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:57:25

Protobuf-generated serializer like 0x141178010: the source in candidate.cpp is right, but the original keeps `this` in r10
across the field-writer calls (LTCG register knowledge), which a standalone unit cannot reproduce (MATCHING_LESSONS: park).
