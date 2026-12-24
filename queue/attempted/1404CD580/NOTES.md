
## 2r-l32k (claude), 2026-12-24 03:52:27Z

The visit of the view loop 0x1404C7E00 (its only caller; that one needs this body in its unit: as a declared call it is 18 lines off).
Every instruction is right; rbx and rdi are swapped (the image has the layer, pack[0], in rbx and the transform, pack[1], in rdi).
Tried without any effect on the swap: order of the two pointers, references, one-member structs, lambdas and inline members with either order,
Matrix as array / fields / class with copy members / memcpy, the branch turned round and with returns, C++14, 75 s of walk.py on three seeds.
g_0000000141736700 is the xz mask {-1, 0, -1, 0}, g_00000001415750D0 is {1, 1, 1, 1}: both must be named globals, not intrinsic constants.
