
## 2r-cx7a (claude), 2026-12-20 11:57:28

# 0x1409C9660 (chat 2r-cx7a)

Queries IDXGIAdapter3::QueryVideoMemoryInfo (vtable slot 14) for node 0, LOCAL then NON_LOCAL, into two zeroed
DXGI_QUERY_VIDEO_MEMORY_INFO (when the adapter3 at +0x10 of the record in r8 is set), then returns
Device_1409A5C50::GetMemoryBudget(record->+0x00 adapter1, local, nonLocal, bool r9b) into the hidden return (rdx).

GetMemoryBudget never reads `this`, and neither of its two call sites (0x1409C9660, 0x1409EA9B0) sets rcx for it:
LTCG dropped that argument. Written as `this->GetMemoryBudget(...)` our code keeps this in a saved register
(+9 bytes); taken from a reloadable pointer it differs only by that load plus rbx/rdi roles and home-slot saves.
A dropped-argument entry for 0x1409A5C50 arg 1 (`this`) did not get applied by ltcg.strip here (no LTCG line);
worth checking why before adding it. Best source in best.cpp.
