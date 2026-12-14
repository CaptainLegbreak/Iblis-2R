
## 2r-8hy5 (claude), 2026-12-14 00:24:53

# 0x140B25150
Deleter of an owning pointer: destroys an object {part at 0 (dtor 0x140B2B9C0), 16 slots of 0x20
(dtor 0x140B29FF0) at 0x20, part at 0x228 (dtor 0x140B2B9C0)} and frees it through the default allocator.
The original destroys the slots with the runtime's `??_M` eh vector destructor iterator (with EH nops);
our implicit destructor inlines a countdown loop and tail-calls Free, 145 bytes against 117, also with
`noexcept(false)` on the member destructors. Same wall as 0x140B276B0's notes.
