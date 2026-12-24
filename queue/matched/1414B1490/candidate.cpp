struct Slot_1414B0D10 { bool bUsed; char pad01[0x13]; int nId; char pad18[0x2408 - 0x18]; };
extern Slot_1414B0D10 g_0000000141C5BC00[4]; // 0x0000000141C5BC00

// 0x00000001414B1490
Slot_1414B0D10* sub_00000001414B1490(int nId)
{
    for (int i = 0; i < 4; ++i)
    {
        Slot_1414B0D10* pEntry = &g_0000000141C5BC00[i];
        if (pEntry->bUsed && pEntry->nId == nId)
            return pEntry;
    }
    return nullptr;
}
