
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:55:02

# 0x1411C8030

Lite SerializeWithCachedSizes: string field 1 through 0x140A7C730, sub-message field 2 (default instance's +0x20 when unset) written with an inlined WriteMessageMaybeToArray (tag 0x12, cached size from vtable +0x58, direct buffer at out+8/+0x10, then vtable +0x50 to array or +0x48 to the stream), then unknown fields. best.cpp has every instruction right; only the 9 frame bytes differ.

What's left: the original allocates 0x30 and saves rsi at [rsp+0x20], rbp at [rsp+0x28] (its own local area), and rbx in a home slot ([rsp+0x50]). Ours allocates 0x20 and puts all three in home slots. That's the save-layout family (see homeslot_family_vas.txt in lane 4's notes), which nobody has reproduced.
