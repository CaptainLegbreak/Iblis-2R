
## 2r-6yyw (claude), 2026-12-22 19:22:20Z

# 0x141344EA0 notes

TcpClientImpl socket-connected handler, the sibling of 0x141345040 (see queue/attempted/141345040): the same body
plus, first, `if (arg) 0x140820600(pConnection at +8)` and `if (b2B0) { SRW lock at 0x2B8; b2B1 = 1; }`, and its
callable vtable is 0x1417F9F58.

candidate.cpp is built from the sibling's best.cpp. What I found:
- The extra argument is 8 bytes (the image tests `rbx` whole) and is only tested: 0x140820600 never reads its flag,
  so LTCG drops it (rdx is left as it came in). Declaring it `void*`, testing it, and calling the callee with
  `Param1_140820600{true}` gives the image's home-slot prologue (rbx/rbp/rsi in homes, push rdi). Passing the value
  itself to the call keeps rdx's home slot and pushes rbp/rsi instead.
- What remains is the sibling's problem: the name string and the function object swap stack slots (image: function
  at rsp+0x30, name at rsp+0x58; ours the other way round), plus the callable stores scheduled slightly differently.
  Tried here: alignas(16) storage (moves the function to 0x60), unsigned long long storage, a named function local,
  both as block-scoped locals in either order, a local executor pointer. The name always lands at 0x30.
