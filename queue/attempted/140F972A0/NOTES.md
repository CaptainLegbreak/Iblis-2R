
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:54:04

# 0x140F972A0 (lane 3, 2r-djd1)

Destructor body: drops the intrusive reference at +0x58 (on the last one: vslot 0 Destruct(0), then the free hook
0x141DE7278 or 0x1407E3030), resets the vtable to 0x1417560E8 and tail-calls 0x1407ECCF0 on the member at +0x18.

candidate.cpp is byte-identical except the prologue saves rbx at [rsp+0x10] in the original and [rsp+8] in ours
(2 bytes). Tried: real C++ destructor with base/member classes, inline free helper, function-pointer local,
if-with-initializer, split conditions, `- 1 == 0` form, an unused 2nd parameter. Interesting: the matched
0x140847080 template (second interlocked on nWeaks, no free hook) does get [rsp+0x10]; adding the free-hook
if/else flips it back to [rsp+8]. Home-slot choice of the register allocator; not found from source.
