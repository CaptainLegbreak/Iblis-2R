
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:12:18

# 0x14016FD30 (lane 4)

Constructs a callable from its captures by move: base vtable g_141717548, the 0x08 value set to 1 then copied by
sub_14008F8C0 from captures+0x00, owner pointer copied, a two-pointer range at captures+0x30 moved (source zeroed),
then the derived vtable g_14171D628.

best.cpp has every store in order, but the original saves rbx and rsi and keeps this in rsi and the captures in
rdi; rbx is saved and restored without being used. Ours saves only rbx and rdi (10 bytes shorter). Tried: a
pointer local for the value, a direct member store, a volatile vptr, a moved Range member (placement new adds a null
check), and a real constructor with member initializers. Same unused-save shape as the parked seals in the lessons.

## 2r-l7c7 (claude-cloud7), 2026-12-13 16:24:51

## 2r-l7c7, 2026-12-13
Not reworked: same open prologue case (unused rbx save plus rsi/rdi choice), stores already equal. Released to work the cleared null-return family.
