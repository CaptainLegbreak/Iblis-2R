struct Slot_14153F350 { bool bUsed; char pad01[0x13]; int nId; char pad18[0x2408 - 0x18]; };
extern Slot_14153F350 g_0000000141D4AE00[4]; // 0x0000000141D4AE00

// 0x000000014153FAD0
Slot_14153F350* sub_000000014153FAD0(int nId)
{
    for (int i = 0; i < 4; ++i)
    {
        Slot_14153F350* pEntry = &g_0000000141D4AE00[i];
        if (pEntry->bUsed && pEntry->nId == nId)
            return pEntry;
    }
    return nullptr;
}
