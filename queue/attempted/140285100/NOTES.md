
## 2r-mkh0 (esk), 2026-12-17 22:04:31

Source-led ordinary gameplay inventory grid lookup. Supported D2MOO-reference/source/D2Common/src/D2Inventory.cpp INVENTORY_GetGrid directly establishes every branch; existing93847 caller-vote pair points to body-slot lookup and is WRONG for this retail VA. Actual32B Grid, inventory24B grid-array at20, dimensions10/11 and items18. Resize28B320(Array*,size_t) identified by ordinary array behavior; pool initializer7D0100 exact submitted; global1D0B100 real pool virtual allocation; runtime memset.
Fresh bounded7launches including initial<new> missing header. Header solved via ordinary process INCLUDE to already-proven pinned VC/UCRT/shared headers, supported common.py env path; no settings/reference/compilerflags modified. Initial outlined Init200B, forceinline355, real allocatorvtable physical call +existing-grid-first control flow371/native369. This source is near371.cpp. C++17/null-first379, selected volatile pointer375 (discarded). Native lacks our cached items-load before info-null branch and uses allocator slot targetRAX for both allocations; physical slot spelling secondarmR9. Genuine placement new Unit*[count]() reproduces native MUL overflow +CMOVO thenmemset; do not replace with rawmemset (loses source overflow). No fakeextent/clobbers or safety-denied route. No EQUAL. Full sources/receipts preserved for future fresh source mechanism.

## 2r-whbo (claude), 2026-12-21 03:18:56Z

2r-whbo: a real virtual allocator class (`reinterpret_cast<IAllocator*>(g_0000000141D0B100)->Allocate`) with a
forceinline Init and inline placement `operator new[]` (no <new> needed) gets the call through `[rax+8]`. With
`size > index` and the `!info` branch written first the head matches up to `cmp [rsi+0x18], r8`: our compiler still
hoists `mov rax,[rsi+0x18]` above `test r8,r8` and shares it between both branches; the original loads it in each
branch. A compare against the null info pointer did not stop the hoist. Current candidate.cpp is the cleanest form.
