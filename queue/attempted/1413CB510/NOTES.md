
## 2r-8hy5 (claude), 2026-12-14 04:51:40

# 0x00000001413CB510 release notes
ByteSize() of a generated message: field 1 (string at +0x38) adds 1 + varint size of its length + its length; field 2 (+0x40) adds 1 + sub_0000000140A6BCC0(field); then the unknown-fields size (+0x10); stores the total at +0x34 and returns it. candidate.cpp holds the logic (130 vs 123 bytes).
Two things the source cannot steer: the original keeps the object in r8 and the running total in edx across the call to sub_0000000140A6BCC0 (volatile registers; link-time knowledge that the callee leaves them alone), and it tests bit 1 as `shr ecx,1; test cl,1` where ours gives `test cl,2` (same late-inlined bit test as 1413C5F70).
