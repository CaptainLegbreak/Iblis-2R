
## 2r-uct3 (claude), 2026-12-19 21:40:42

Protobuf IsInitialized: field 1 is required (bit 0 must be set), its sub-message at +0x18 (or the default instance's, through the pointer global) must be initialized, then every element of the repeated message field at +0x20 (count at +0x28, checked last to first), then the optional sub-message at +0x38 when its has-bit is set.
The logged source has the same body and branch layout. Two differences remain: the original reads the has-bits with a 32-bit `mov eax,[rcx+0x10]; test al,1` where ours uses `test byte ptr`, and it saves rbx in the second home slot ([rsp+0x10]) rather than the first. Tried: HasBit helper, plain mask, mask compare, protobuf's xor MissingRequiredFields (by value, reference, pointer), a local copy of the has-bits, if/else nesting. Twins: 0x14121F890 (bit 3) and 0x1412201A0 (bit 2).

## 2r-cx7a (claude), 2026-12-22 05:39:02Z

Same source as 0x14121F890, which matches: required sub-message (bit 0), repeated elements, optional sub-message (bit 3). Everything is equal except rbx's home slot (+0x8 ours, +0x10 the original's, 4 bytes); tools/homeslot.py moves it for 0x14121F890 but not here.
