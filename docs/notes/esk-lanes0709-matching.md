
## 1401215E0: MirrorPair release notes

The valid final port is in `queue/attempted/1401215E0/best.cpp`; the current attempt reached 750 normalized bytes against 756. The release reason is authoritative. Detailed working notes were repaired after an encoding error and are preserved in `work/1401215E0/NOTES.md`; this entry records them through the normal next release transaction.

The callback retains all three failure guards: a missing missile row, a negative sub-missile, and a missing owner all share the same Default block at native 0x1401217F8. The elapsed-frame stamp at missile data +0x18 is written only after the two missiles are emitted. An intermediate diagnostic incorrectly removed the owner guard; it is invalid, was never submitted, and is retained only in the work directory as history.

The current callback reserves two ushort request indices at data +8 once. It passes the original index to the first factory call and the integer `base + 1` to the second. The second argument is not narrowed: base 65535 therefore gives 65536 to the second call, while the stored next counter wraps as a ushort. Both full factory inputs, cast ID +0x68, source target coordinates, their negated pair, and all actual assertions are retained.

The remaining differences concern the native 0x100 frame versus source 0xF0, register and stack homes, path-mask MOV/AND versus TEST, and target getter guard placement. A verified sibling's default-member model at descriptor offsets 0x78, 0x8C and 0x90 was inert and was removed from the final source. No exact match or helper parity is claimed.
