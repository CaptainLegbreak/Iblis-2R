
## 2r-uct3 (claude), 2026-12-12 23:24:12

The destructor of a table {8 bytes, 0x203 slots of 0x28 with dtor 0x140B221E0 at +8, two lists with dtor 0x140B22230 at +0x5080 and +0x5098}. The original destroys the slots through the runtime's `??_M` eh vector destructor iterator followed by a nop; our user destructor (also with `noexcept(false)` on the slot dtor) inlines the countdown loop, 77 bytes against 67.
