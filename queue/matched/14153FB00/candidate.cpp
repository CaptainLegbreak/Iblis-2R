struct Entry_14153FB00 { bool bUsed; char pad01[0xF]; int nId; char pad14[0x2408 - 0x14]; };
extern Entry_14153FB00 g_0000000141D4AE00[4];   // 0x0000000141D4AE00
// iblis: differs this unit's own view of the types; same registers and sizes

// Finds the entry with the id, looking at used entries only when asked to.
// 0x000000014153FB00
Entry_14153FB00* sub_000000014153FB00(int nId, bool bUsedOnly)
{
    for (int i = 0; i < 4; ++i)
    {
        Entry_14153FB00* pEntry = &g_0000000141D4AE00[i];
        if (bUsedOnly && !pEntry->bUsed)
            continue;
        if (pEntry->nId == nId)
            return pEntry;
    }
    return nullptr;
}
