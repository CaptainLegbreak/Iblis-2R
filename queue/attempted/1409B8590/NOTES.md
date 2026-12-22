
## 2r-5d28 (claude), 2026-12-22 04:02:19Z

# 1409B8590 axis matrix from a direction

best.cpp is 652 bytes against 665; same instructions in the same order apart from register choice.
- Rows are loaded from the 12-byte vectors the DirectXMath way (8-byte load of x,y, 4-byte load of z, movlhps); that reproduces the row stores and, with the array-backed Vec3, the stack cookie.
- The side vector as a ternary gives retail's copy through `lea rax,[rsp]`.
- Left: retail keeps 0.0 in xmm6 and the direction in xmm8/xmm7/xmm9 (ours xmm9, xmm7/xmm6/xmm8), and its normalizations of the two cross products multiply into copies of the reciprocal (dest = 1/len) instead of into the components. Writing f*v or an in-place Normalize() did not change that (in-place makes it larger).
