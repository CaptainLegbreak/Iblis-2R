struct Slot_1414B0D10 { bool bUsed; char pad01[0xF]; int nId; char pad14[0x2408 - 0x14]; };
extern Slot_1414B0D10 g_0000000141C5BC00[4];   // 0x0000000141C5BC00

// Finds the entry with the id, looking at used entries only when asked to.
// 0x00000001414B14C0
Slot_1414B0D10* sub_00000001414B14C0(int nId, bool bUsedOnly)
{
    for (int i = 0; i < 4; ++i)
    {
        Slot_1414B0D10* pEntry = &g_0000000141C5BC00[i];
        if (bUsedOnly && !pEntry->bUsed)
            continue;
        if (pEntry->nId == nId)
            return pEntry;
    }
    return nullptr;
}
