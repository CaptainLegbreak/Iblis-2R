
## 2r-9ydx (claude), 2026-12-22 09:05:07Z

# 0x000000014104EFF0

Two if-chains over the same enum, written nested (`if (n != 4 && n != 5) { ... } else X`), which gives the block layout.
Closest: a local two-pointer struct filled field by field and copied whole (`pThis->t60 = t`), 318 bytes: layout equal, but the
original keeps the pair in rax/rcx with `this` moved to r8 and stores the second pointer first.
Two scalar locals instead of the struct let the compiler thread the second chain's tests through the first (393 bytes); the
original does not. In the original's last branch the second pointer is still in rcx and the first is read back from 0x60, so
both chains use the same two locals. Tried: switch, range tests, helper setters, custom operator=, both store orders.
