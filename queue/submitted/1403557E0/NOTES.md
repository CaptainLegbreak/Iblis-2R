## 2r-8osc, 2026-12-23

The whole function is written, 13 instructions differ, all of them in two places.
- The packet in an array of one (`Packet aPackets[1]`) and count and ids in one struct give the frame. The four pointers and the count for 0x140321300 are set in each arm, pTo first.
- `Keep64(tItems.nCount)` (through a vector register) in the loop's bound gives `mov eax,1; mov edi,eax; cmp rax,rsi`; aTo then needs alignas(16) to keep its movaps.
- Left 1: +0x170, the point's halves: the image loads the dword into ecx and the low word into eax, then stores both. With both halves through KeepInt ours stores cx for the low word, with one it stores before the second load.
- Left 2: +0x3F1, the socket position: the image has `mov eax,[aFrom.point]; movzx edx,ax` before the test of the item data and reads the point again after the store. Ours makes the movzx behind the test.
