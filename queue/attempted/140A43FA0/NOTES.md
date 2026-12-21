
## 2r-8hy5 (claude), 2026-12-21 00:41:12

# 140A43FA0 log one D3D11 info-queue message (2r-8hy5)
Closure {size_t* pLength, Owner* (log at +8, ID3D11InfoQueue at +0x288), UINT64* pIndex}: _alloca(*pLength),
GetMessage (slot 5), then sub_140A154C0(log, severity table byte g_141763748[msg->Severity], 0, tag{word 1, dword 0}
passed by value as p4, 1, "D3D11: %s (%d)", desc, id). 216 vs 215: ours shares one register for the constant 1 of the
tag and n5; the original stores both as immediates and builds the tag late. Tried a helper, bool/short tag layouts.
