
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

Best source: 8 instructions differ, the rest is equal (two of the eight are dropped-argument setups).
- Solved on the way: 0x14028A540's body goes into the unit as `static __declspec(noinline)` (r10 lives across the call); the player and the item id are copied into locals right before the item lookup (the id then takes the home slot of rcx); the two "first item of this class" searches are `__forceinline`.
- Left: +0x172 `mov rcx, r9` (the null path pointer copied as zero in the item's coordinate getter) and +0x1AA two dword zero stores of the target place that ours merges into one qword.
- Tried for the stores: every order of the members, shorts or one dword for the point, helper, constructor, copy, a constant through a vector register, an empty loop between them. For the path: if/ternary/local forms of both getters.
