// D2R-only: releases *ppObject through the global owner and clears it. Written from the disassembly.

extern void* g_0000000142800080;   // 0x0000000142800080

void sub_0000000140EB41B0(void* pOwner, void* pObject);   // 0x0000000140EB41B0

// 0x0000000140E1FB40
void sub_0000000140E1FB40(void* pThis, void** ppObject)
{
    if (*ppObject)
    {
        sub_0000000140EB41B0(g_0000000142800080, *ppObject);
        *ppObject = nullptr;
    }
}
