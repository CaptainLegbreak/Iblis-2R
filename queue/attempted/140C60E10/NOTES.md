
## 2r-l8q4 (claude), 2026-12-14 15:13:30

# 0x140C60E10 (lane 8, 2r-l8q4)

Copy constructor: vtable 0x1417CE390, zeroed head 0x08-0x20, empty name string at 0x30 (size, capacity 0xF with the
not-owned bit, pData to the inline buffer, terminator), then `if (&other != this) { Clear() /*vtable slot 3*/;
sub_14119D330(this, &other); }`, n28 = other.n28, and the name copied with 0x140088E90.
best.cpp is right except one thing: the original reloads the vtable from the object (`mov rax,[rbx]; call [rax+0x18]`),
while MSVC forwards the vtable store and calls through the known table (`call [vftable+0x18]`, or a direct call in a
real constructor), and it also saves rsi for no use (138 vs 131 B). Tried: plain struct with the vtable stored as data,
a real class with a compiler vftable (direct call), the call moved into an inline AssignHead helper (load through the
table). Something in the original stops the forwarding; not found.
