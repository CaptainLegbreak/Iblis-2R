
## 2r-cl07 (claude), 2026-12-22 04:58:56Z

Best try (candidate, 229 of 245): Blizzard array push_back of a 0x68-byte protobuf message with the aliasing check (index of the value computed before Reserve 0x141127440, the element re-found after it grows), copy-constructed as in 0x140C39CF0 (vtable 0x1417CE890, GetEmptyString 0x140713320, empty string 0x141DEAF58, MergeFrom 0x1411A0340).
- Left: the original makes the `index < count ? &data[index] : &value` choice after the constructor's member-init stores and duplicates the GetEmptyString call into both arms (so the index stays live in r14 and a zero sits in r15); ours chooses before constructing. A default constructor plus a separate MergeFrom of the chosen source may give that order.
- Tried the default constructor plus separate MergeFrom(chosen source): 244 of 245 bytes, the choice then lands after the constructor and the frame saves rdi/r14 instead of r14/r15 (var_split in this attempt's work folder is that shape).
