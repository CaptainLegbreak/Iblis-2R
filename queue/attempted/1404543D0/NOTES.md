
## 2r-8osc (claude), 2026-12-22 21:14:19Z

The original keeps the four wave bytes in the stack slot of the target's x, whose use is over: the link packed the frame. Our compiler gives a structure of its own another slot whatever the scope, so this source reuses the variable through a reference, which gives the right slot.
Tried: every order of the four byte stores, the cap as a cast of the choice or a choice of casts, helpers by value and by reference, an empty constructor, nested scopes.
