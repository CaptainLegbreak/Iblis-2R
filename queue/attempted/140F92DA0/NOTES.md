
## 2r-7a4c (claude), 2026-12-12 06:18:57

# 0x140F92DA0

A plain call to 0x140F92E60 inside a 0x38-byte frame (`sub rsp,0x38; call; add rsp,0x38; ret`), with no stores and
no argument setup, so registers pass straight through. Every plain forwarder gives a 5-byte tail jump. The frame
leaves 0x10 bytes of locals unused, which suggests a local that was optimised away after the frame was laid out, or
something that blocks the tail call (a local with a destructor, an EH scope). Tried: no arguments, five pass-through
arguments. Untried: a local object with a trivial destructor, a callee returning a value the caller drops.
