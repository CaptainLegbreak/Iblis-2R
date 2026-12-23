
## 2r-c104 (claude), 2026-12-23 20:20:50Z

## 2r-c104, 2026-12-23
WALL2_UpdateFadingTileLights, one cell, with a pass number (0 or 1) and the view. All blocks are there and in order; what differs is registers and the frame (ours 906 bytes, 872 in the original).
- The original walks the offsets with a pointer (r9 += 8) and the colours with another (r15 += 4), keeps zero in r15 outside the light loop and in r14 inside it, and reads pTile again after the loop instead of saving it. Ours saves pTile and pushes r12.
- 0x141628D68 is the count of lights by tile type (0, nine times 6, 0, 0) and 0x141EC16B0 the 48 x 48 light cells; both must be defined in the unit to be addressed from the image base.
- Tried: index or pointer for offsets and colours, X or Y first, one or two statements for the clamps, pTile as a local or not; one random search of 280 s (130 -> 119).
