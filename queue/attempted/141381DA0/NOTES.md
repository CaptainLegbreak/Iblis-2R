
## 2r-cl07 (claude), 2026-12-22 11:56:21Z

# 0x141381DA0

Re-arms a session keep-alive timer (this is the part at +8 of the session): sets +0x2F1, cancels timer +0x308 on the timer service (+0x20, slot 0x20), then schedules a new one for 900000 ms (slot 0x18) with an empty name and a one-pointer callable (vtable 0x141800018, copy at 0x1413830A0) capturing the session (this - 8), stores its id at +0x308, and calls 0x141381A80 on the session.

Only a store moves: the original writes the captured pointer between loading the service vtable and loading slot 0x18; ours writes it before the vtable load. The schedule slot has to be read before the arguments are built (a function pointer taken first), which this source does through an explicit vtable struct.
