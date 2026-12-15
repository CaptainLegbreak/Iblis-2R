
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:54:19

# 0x140681720

Finds the AutoSuggestContainer child, calls vtable +0x48 and +0x50 with the bool on each child (end pointer hoisted), then on the container. Whole body matches except one register: the original loads the first in-loop vtable into rax, ours into r8 (1 byte longer). Tried bool/uchar/char params, signed count, bool returns, pure virtuals, reference local, do-while, lambda, index loop, if-block form: all keep r8.
