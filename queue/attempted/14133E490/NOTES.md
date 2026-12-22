
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:40:31Z

# 0x14133E490 (logger forward: weak-locked listener, else the sink)

Same blocker as 0x140C70490 and 0x140C6FF40: the image's weak-lock loop (`test eax,eax; je; lea; lock cmpxchg;
jne back-to-test`) is not rotated, ours always is (success becomes a branch target), so the layout and length differ
(ours 272, image 260). Logic in candidate.cpp follows the image (thread-id probe, enabled/sink checks, listener
Notify at vtable +8 or sink Write at +0x40, then the strong release with destroy at +0x10 and delete-this at +0x18).
