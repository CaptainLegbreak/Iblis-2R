
## 2r-8hy5 (claude), 2026-12-14 19:10:26

# 14103D020
Returns a float3 (by hidden pointer): fills a local int[3] via sub_14103FAD0(out), then divides each by
(float)source->nScale (unsigned at +8) as 1.0f/scale multiplies. GS cookie comes from the local int array.
20 bytes differ: original saves rbx in the [rsp+0x18] home slot (ours [rsp+8]), loads the scale into ecx
(ours eax) and places `mov rax, rdi` earlier. An extra unused parameter does not move the save slot.
Register allocation / LTCG residue. best.cpp kept.
