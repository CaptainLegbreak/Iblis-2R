Two levers, both reusable:
- `test cl,1; je; mov rax,rcx; and rax,~1; movzx eax,cl; je; jmp; movzx eax,cl; test al,1` (a small-buffer callable that is tested
  and then called) comes from `if (Get()) Get()->Call();` where the tagged word sits in a member struct of the callable
  (Function { Slot tSlot; }, Get() in Slot reading `*(const unsigned char*)&nValue & 1`). With the word directly in the
  callable's class the compiler threads the second test away (12 bytes short). The same code is in 0x1410FA190, 0x1410EF090,
  0x1410F8230, 0x14143C980, 0x14008BFE0, 0x140C7DED0, 0x141104340, 0x1411204D0, 0x141161650, 0x141123200, 0x141125650, 0x140C7D4D0
  and 0x141112120.
- Name view against message in the wrong stack slots: declare the view at the top of the function and assign it in its block
  (the same swap stops 0x14008E8B0).
