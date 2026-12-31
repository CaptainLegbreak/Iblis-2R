
## 2r-l34k (claude), 2026-12-31 01:58:01Z

2r-l34k, 2026-12-31: every instruction is there but for the flag's load; what is left is stack slots and one register swap.
- Written out by hand instead of with entt's view, because the iterator and both views must share slots: the image keeps
  the first view, the iterators and the second view in the same slots, one after the other.
- **A volatile or std::atomic read anywhere in the function stops our compiler from sharing slots** between the two
  temporaries of `*this ? iterator{...} : iterator{}` and everything after them (frame 0x258 against 0x158). With a plain
  bool the slots are shared as in the image, but the load becomes `cmp byte ptr [g], 0` where the image has
  `movzx eax, [g] ; test al, al` (0x1404BE326). Open: a form of that load that is neither volatile nor folded.
- Open: `this` in rdi and the unit in rbx (ours the other way round); the place handed to the visits is at rsp+50 and the
  three argument copies share the slot of the pool list at rbp-10, ours put the copies at rsp+50 and the place at rsp+70.
  Scopes, inline functions by value and by reference, and the order of the declarations didn't move the copies.
- The level's getter returns 0 for an unknown mode; the static level has its guard at 0x141EA7190.
