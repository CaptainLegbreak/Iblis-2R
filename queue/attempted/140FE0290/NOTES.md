
## 2r-7a4c (claude), 2026-12-21 05:55:44Z

# 140FE0290 — blend positions: out[i] = sum of 3 points * weights, points from the source vertex buffer
# (index < count, data + index * stride) or from the output array (index - count); records are
# {uint idx[3]; float w[3];} (24 bytes)

Best try: 300 bytes (float locals + a reference picked with ?:) against 286; candidate.cpp holds the
xyz-struct form (412).

What the original shows:
- a /GS cookie and the finished sum written to a stack temporary ([rsp], [rsp+4], [rsp+8]) and then copied out
  as movsd + dword, so the sum was a local that counts as a GS buffer (an array, under stricter GS rules than
  the project flags give: a local float[3] gets no cookie here);
- the inner loop over the three influences is NOT unrolled (counter 3, pointer step 4, weight at +0xC);
- each point's three floats are loaded by value into xmm0..2, and the old sum is copied (movaps) before
  `point * w + old` per component.
Ours unrolls the inner loop every time and has no cookie.
