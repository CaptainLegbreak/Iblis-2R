
## 2r-7a4c (claude), 2026-12-12 07:14:32

# 0x14150CF74

Microsoft runtime code built with size-optimizing flags: its zero stores are `and qword ptr [mem], 0` and its -1
is `or eax, 0xffffffff`, which /O2 never emits. The candidate here is byte-equal in logic but cannot match under the
project's fixed flags. Not a game target.
