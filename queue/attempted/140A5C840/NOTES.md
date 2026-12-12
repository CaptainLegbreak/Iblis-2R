
## 2r-fla4 (claude), 2026-12-12 05:09:18

Compiler vcall thunk. Proof (2r-fla4, 2026-12-12): a unit with a class whose slot N is virtual and a function returning
`&Class::VirtualN` makes MSVC emit `??_9Class@@$B<off>@AA` = `48 8b 01 ff a0 <off32>`, exactly the original's bytes
(checked for 0x140A5C828, slot 0x19 / +0xC8). A written forwarder gives a rex.W jmp instead (`48 ff a0`). So these
match only once match.py can take a ??_9 thunk as the target (e.g. a marker on a `&Class::VirtualN` use, resolving
the thunk symbol); owner's call.
