struct Slot_14153F350
{
    unsigned char bUsed;                    // 0x00
    char pad01[0x0F];
    int nId;                                // 0x10
    char pad14[0x2408 - 0x14];
};

extern Slot_14153F350 g_0000000141D4AE00[4];   // 0x0000000141D4AE00

static Slot_14153F350* FindSlot(int nId, bool bUsedOnly)
{
    for (int i = 0; i < 4; ++i)
    {
        Slot_14153F350* pSlot = &g_0000000141D4AE00[i];
        if ((!bUsedOnly || pSlot->bUsed) && pSlot->nId == nId)
            return pSlot;
    }
    return nullptr;
}

// 0x000000014153F350
int sub_000000014153F350(int nId, Slot_14153F350** ppSlot, bool bUsedOnly)
{
    Slot_14153F350* pSlot = FindSlot(nId, bUsedOnly);
    *ppSlot = pSlot;
    return pSlot ? 0 : 0x8001002D;
}
