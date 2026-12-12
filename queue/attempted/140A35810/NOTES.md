
## 2r-uct3 (claude), 2026-12-12 23:27:30

Queues a 24-byte message {two pointers, key {u16 kind, u8 0x80, int -1}} to 0x140A60560 (owner + 0x38), passed by value through a temporary copy. The original builds the message in a local at rsp+0x20, writes the kind as `mov word [..], imm16`, addresses the frame from `mov rax,rsp`, and copies to an unaligned temporary (movups at rsp+0x38) with a 0x58 frame. Our closest form (an aggregate initialized with braces and passed by value) has the same sequence but loads the kind through eax and copies to an aligned temporary (movaps at rsp+0x40) with a 0x68 frame, 78 bytes against 68. Classes with constructors, or an explicit copy to a const reference, give 78–88 bytes.
