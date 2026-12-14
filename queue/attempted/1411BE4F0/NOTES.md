
## 2r-8hy5 (claude), 2026-12-14 03:59:28

# 0x1411BE4F0 release notes

Protobuf serializer: optional submessage field 1 (tag 0x0A, cached size at child+0x14 as a varint
through sub_140A6B9B0, then sub_1412A32D0(child, target)), then the unknown fields via Get.
candidate.cpp has the right logic. The original keeps the child pointer in r8 across the call to
sub_140A6B9B0 (whole-program register knowledge that the varint writer leaves r8 alone) and so needs
no saved register; our single-unit compile must assume r8 is clobbered and saves the child in rbx/rdi,
which changes the frame. Not reachable from source in a one-unit compile.
