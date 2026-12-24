Two levers, both reusable:
- `test cl,1; je; mov rax,rcx; and rax,~1; movzx eax,cl; je; jmp; movzx eax,cl; test al,1` (a small-buffer callable that is tested
  and then called) comes from `if (Get()) Get()->Call();` where the tagged word sits in a member struct of the callable
  (Function { Slot tSlot; }, Get() in Slot reading `*(const unsigned char*)&nValue & 1`). With the word directly in the
  callable's class the compiler threads the second test away (12 bytes short). The same code is in 0x141075DF0, 0x14106ADB0,
  0x141073E90, 0x1413ADAF0, 0x14007CEA0, 0x140C025A0, 0x14107FF80, 0x14109BDA0, 0x1410DD1D0, 0x14109EAD0, 0x1410A0F20, 0x140C01BA0
  and 0x14108DD40.
- Name view against message in the wrong stack slots: declare the view at the top of the function and assign it in its block
  (the same swap stops 0x14007EE30).
