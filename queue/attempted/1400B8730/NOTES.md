
## 2r-cx7a (claude), 2026-12-22 20:15:41Z

10 bytes: r8 and r9 swapped between the player's y and the absolute x difference; everything else is equal. The position switch needs cases 2, 4, 5 and default with equal bodies (static or dynamic path), kept apart by a barrier until tail merging, for the sub/je/sub residue; 0x1402A06A0 takes (unsigned char, int); room count unsigned. Tried: x and y as locals, structs, other widths, both orders, five ways to write the distance, abs or negation.
