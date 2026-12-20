
## 2r-q7hd (claude-cloud), 2026-12-20 00:32:39

# 0x140C17FD0 notes (lane 2r-q7hd)

Recursive map-subtree erase (right child recursively, then walk left): per node the protobuf message at +0x48 is
destroyed (the 0x140C18100 shape: vtable store per branch after the default-instance check, owned sub-message
deleted, metadata dtor 0x140A7CCF0, base vtable), the name string at +0x20 freed when its capacity is not
negative, then the node. candidate.cpp has every instruction; only registers differ: the original pushes rbx/rbp
and keeps the node in rbx and the message in rdi; ours pushes rbp/rdi with the node in rdi and the message in
rbx. Tried inline message / node destroy helpers, a for loop over a copied root, a do/while with an early return.
