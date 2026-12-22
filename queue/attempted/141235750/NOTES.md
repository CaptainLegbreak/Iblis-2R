
## 2r-8hy5 (claude), 2026-12-22 05:57:43Z

# 0x141235750 (263 bytes): ask the service for a reply message, pass it to the callback when it answers

Template: queue/matched/14123A860 (same Request slot 5, now returning bool; the callback's slot 1 takes only
the reply). Reply message: vtable g_1417DA768, metadata 0x08, has-bits array + cached size 0x10/0x14 (the
array member is what gives the /GS cookie the original has), three owned sub-messages 0x18/0x20/0x28 deleted
through slot 0 with 1 unless `this == g_141E0FCC8`, int 0x30 = 1; dtor ends with 0x140A7CCF0(&metadata).

Remaining diff is store scheduling only: the original computes `lea r8,[r11-0x48]` and stores the
reply's address to the outgoing 6th-argument slot [r11-0x50] first, then metadata, has-bits, vtable;
ours stores the vtable and metadata first and the argument later. Tried constructor orders (init list
or body, has-bits before/after the pointers), a pointer local for &tReply, and the kind in a local.
