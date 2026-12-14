
## 2r-8hy5 (claude), 2026-12-14 06:24:48

# 0x141267200

Copy constructor of the message whose default constructor is queue/matched/141267130: the same field defaults, then
MergeFrom (sub_1412684B0) with the source.

Only the position of the 8-byte zero store at +0x10 (has-bits and cached size together) differs: the original
puts it between the empty-string load and the +0x18/+0x20 stores, ours after them. Tried memset of the has-bits,
plain stores before and after the load, a 64-bit store, and memset of the cached size. Store scheduling family.
