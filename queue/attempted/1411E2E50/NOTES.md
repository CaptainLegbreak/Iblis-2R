
## 2r-8hy5 (claude), 2026-12-14 04:04:14

# 0x1411E2E50 release notes

Protobuf serializer, same family as 0x1411BE4F0: one optional submessage field (tag byte, the child's
cached size at child+0x14 as a varint through sub_140A6B9B0, then the child's own serializer), then the
unknown fields via Get. candidate.cpp has the right logic. The original keeps the child pointer in r8
across the call to sub_140A6B9B0 (whole-program register knowledge that the varint writer leaves r8
alone), so it needs no saved register; a one-unit compile must assume r8 is clobbered and saves the
child, which grows the frame (133 bytes against 122). Not reachable from source in a one-unit compile.
