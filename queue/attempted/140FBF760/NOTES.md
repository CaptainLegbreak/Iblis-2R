
## 2r-uct3 (claude), 2026-12-19 23:13:17

# 0x140FBF760

Fills an array of 8-byte values with max(size of the object at +0x60/+0x64 as floats, the global minimum at
0x141D382F0). Logic is in candidate.cpp and compiles to the right instructions.

Blocker: the original keeps the fill pointer in r10 and the count in r9d across the call to 0x140FC6D00 (a small
float max leaf), which needs register knowledge of the callee that a plain compile does not have. Ours saves the
argument in rbx instead (116 vs 154 bytes). The original also has a stack cookie; a GS buffer for the float pair
would be needed as well. Same family as "value kept in volatile register across a call: park".
