
## 2r-q7hd (claude-cloud), 2026-12-20 00:48:14

# 0x140B93980 notes (lane 2r-q7hd)

Splay-tree insert: splays the root on the key (0x140B93870), then puts the new node at the root (left or right of the
old root), or, for an equal key, links it into that key's ring (+0x10/+0x18) with the placeholder key at
0x1416A8248 and keeps the root. candidate.cpp has the logic. Blocked like the LTCG ByteSize family: the original
keeps the new node in r10 (a volatile register) across the call to 0x140B93870, which only link-time code
generation can do (it knows the callee leaves r10 alone); a unit compile has to put it in a callee-saved register.
