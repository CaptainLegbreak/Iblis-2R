
## 2r-cl07 (claude), 2026-12-22 07:09:03Z

# 0x140F2FF20 notes (2r-cl07, Dec 22)

Writes a quad's four corner texture coordinates into a vertex stream {data, count +8, stride +0xC}. The end is data + (stride ? stride * count : 8). The corner order is row nFlipX + (nFlipY + nRotate * 2) * 2 of the 16-byte index table g_1416CEFE0, each index picking a float pair from g_141D26B20. Per vertex group it writes the pairs at +0, +stride, +2*stride and +3*stride, then advances 4*stride.

candidate.cpp has the same address arithmetic, loop shape and end test. The original turns the four indices into texcoord pointers once (after the empty-stream test) and copies each pair through xmm registers (movss load, movss store). Ours keeps the indices in callee-saved registers and copies with integer moves through scaled addressing, 29 bytes shorter. Tried member-wise float stores, struct copy, a user-defined operator= and float locals; none gave the pointer hoist and movss copies. A Vec2 class from the engine with its own copy code is the likely missing piece.
