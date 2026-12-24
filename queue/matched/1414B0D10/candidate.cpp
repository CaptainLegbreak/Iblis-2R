struct Slot_1414B0D10
{
    unsigned char bUsed;                    // 0x00
    char pad01[0x0F];
    int nId;                                // 0x10
    char pad14[0x2408 - 0x14];
};

extern Slot_1414B0D10 g_0000000141C5BC00[4];   // 0x0000000141C5BC00

static Slot_1414B0D10* FindSlot(int nId, bool bUsedOnly)
{
    for (int i = 0; i < 4; ++i)
    {
        Slot_1414B0D10* pSlot = &g_0000000141C5BC00[i];
        if ((!bUsedOnly || pSlot->bUsed) && pSlot->nId == nId)
            return pSlot;
    }
    return nullptr;
}

// 0x00000001414B0D10
int sub_00000001414B0D10(int nId, Slot_1414B0D10** ppSlot, bool bUsedOnly)
{
    Slot_1414B0D10* pSlot = FindSlot(nId, bUsedOnly);
    *ppSlot = pSlot;
    return pSlot ? 0 : 0x8001002D;
}
