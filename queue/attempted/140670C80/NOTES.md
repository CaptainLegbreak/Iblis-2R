
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:50:44Z

# 0x140670C80 (send a kind-1 request named by a string view, id from the registry)

candidate.cpp matches the logic (thread-safe static Initializer as in verified 0x140157A00, request local with a
0x28-byte string, the string's dtor) but is one byte short: our compile keeps 0 in rsi across the calls (3 pushes) for
the request's zero fields, its +0x38 null and the capacity compare; the image zeroes ecx locally for the first two
stores and writes the others as immediates (pushes only rdi, rbx in its home). Same difference as 0x140D28830.
Tried: +0x38 cleared in the ctor body or by a member ctor, the owned flag as a bitfield. No change.
