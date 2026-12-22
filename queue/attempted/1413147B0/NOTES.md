# 0x1413147B0 (g229, 815 bytes)

Same shape as matched 141316820 / 141316520 / 141319630 (Registry::Build of a
listener state with shared handler + queued Owner record). Source adapted from
queue/matched/141316820/candidate.cpp. Differences:
- Handler object is 0x3a8 bytes; its out-of-line constructor is
  sub_00000001413609D0 (at +0x10 of a 0x3b8 make_shared block).
- Function has four extra stack arguments (args 5..8 at [rbp+0x80..0x98])
  forwarded to the handler constructor call: rcx=this, rdx=pSource,
  r8=&pContext->p08, r9=arg4, then args 5..8 on the stack.
All globals, State, RefCount, MakeShared, Slot, MakeCallback, Owner and List are
identical to 141316820.

Best compile: 847 vs 815. Incoming stack args are copied to local slots at
entry ([rsp+0x48..0x60]) and read from there at the call, and r12/rdi swap
roles (pSource in rdi, arg4 in r12 instead of the original pSource in r12, arg4
in rdi). Removing the inlined Owner/Text/Slot locals from the body removes the
copies (v8/v6: 235-394 bytes, prologue matches), so the hoist comes from the
register allocation MSVC picks once the inlined Owner temporary code is in the
function. Tried: MakeShared args by value vs A&..., explicit 7-arg block ctor,
direct placement-new + call (no template), local Owner + move, Push by value
(821 bytes), direct return: all keep the hoist. Not found: a source form that
makes MSVC read the stack args at the call as the original does.
