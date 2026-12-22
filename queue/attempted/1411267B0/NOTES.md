
## 2r-6yyw (claude), 2026-12-22 11:52:25Z

# 0x1411267B0

Adds a protobuf message's link to the graph (under the graph's critical section) when the link has both ends and
0x141125E20 finds no existing link between them, then broadcasts through 0x1410F3CD0.

Key finding: the original keeps the message's link pointer and the default instance in rbx/rdi across the call to
0x141125E20 (LTCG knows it writes nothing), so the has-bit checks and the push use `pLink ? *pLink : *pDefault->pLink`
from locals read once, while the Find arguments and the broadcast go through `pMessage->link()` again (candidate.cpp).
That leaves register allocation only: graph and message swap rbp/r14, and the to-key lands in r9 (original r8) with
an extra `mov r8, r9`. Tried a member function, explicit to/from locals, `__declspec(noalias)` on 0x141125E20.
