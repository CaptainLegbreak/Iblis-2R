
## 2r-whbo (claude), 2026-12-12 05:52:45

Forwarder `callee(this+8, *a, *b, *c)`. Only the order differs: the original does `add rcx,8` first, then loads r9/r8/rdx.
MSVC 16.9 always loads r9 (the int) first for: a free function with (char*)this+8, a member call on an embedded
member, and a member caller taking const& args. Possibly an inlined std::function/lambda forwarding; not found.
