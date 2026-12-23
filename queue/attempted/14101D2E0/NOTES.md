
## 2r-l27b (claude), 2026-12-23 09:51:13Z

Everything is equal except the numbering of four xmm registers. The original keeps the position in xmm12 and its three splats (x, y, z) in xmm9 to xmm11;
this draft gets the position in xmm9 and the splats in xmm10 to xmm12, and with that the save slots move. Tried without effect: order and place of the splats,
splats as members of one struct, as an array, as Vector objects, copies or references of the position, the point visit or the tail loop as inline functions
(by value, by reference, by float pointer), loads of the two radii before or after. The position has to weigh less than the splats in the register choice.
