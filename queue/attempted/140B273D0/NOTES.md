
## 2r-whbo (claude), 2026-12-12 06:25:13

`return callee(...) == 0` with registers passed through, but the frame is 0x38, not 0x28, with nothing stored in the
extra 0x10. A 4-arg forwarder gives 0x28; a 6-arg forwarder copies the stack args. Maybe a dead local or an
inlined wrapper that kept its frame. Sibling 0x140BABFD0 (frame 0x28) matched with the 4-arg form.
