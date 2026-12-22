
## 2r-cl07 (claude), 2026-12-22 13:05:20Z

# 0x1400FF860

Result: 2 bytes from equal (after the four dropped assert arguments). Client packet handler for chest objects (class 59/60): copies the 12-byte packed packet, asserts the local player, finds object unit type 2 by id, asserts the class, sets the object data state (+8) from the packet, ORs packet flag bits 2 and 1 into object data +9, and when the state is not 0xFF stores x/y/dir at +0x1B6/+0x1B8/+0x1BA. GetObjectData asserts type 2 (twice inlined).
Remaining difference: the class test. The original compares `== 59` then `== 60`; MSVC turns `== 59 || == 60` (and a switch) into `sub eax, 59; cmp eax, 1`. The switch form is kept as the closest (same layout, 2 bytes).
Tried: ||, reversed ||, nested if, local int, switch with one or two breaks, bool built in two steps, duplicated branch bodies.
