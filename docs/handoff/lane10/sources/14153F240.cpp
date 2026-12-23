struct Codec_14153F730;
void sub_000000014153F730(Codec_14153F730* pCodec);   // 0x000000014153F730

struct Slot_14153F240
{
    char pad00[0x10];
    int nId;                                // 0x10
    int nKey;                               // 0x14
    int nVersion;                           // 0x18
    char pad1C[0x2408 - 0x1C];
};
extern Slot_14153F240 g_0000000141D4AE00[4];   // 0x0000000141D4AE00
// iblis: differs the tree's Slot_14153F350 is a partial view without the key and version this function writes
extern unsigned char g_0000000141D53E20;   // 0x0000000141D53E20

static __forceinline int Open(Slot_14153F240* pSlot, int nVersion, int* pId)
{
    if (++g_0000000141D53E20 == 0)
        ++g_0000000141D53E20;
    int nId = (g_0000000141D53E20 << 8) + nVersion;
    *pId = nId;
    pSlot->nId = nId;
    pSlot->nVersion = nVersion;
    sub_000000014153F730((Codec_14153F730*)pSlot);
    return 0;
}

// Opens a slot for a version (at most 4) and returns its id: first a slot with a key but no id, then any free one.
// 0x000000014153F240
int sub_000000014153F240(int nVersion, int* pId)
{
    int tResultFound = 0x8001002D;
    if (nVersion > 4)
        nVersion = 4;
    for (int i = 0; i < 4; ++i)
        if (g_0000000141D4AE00[i].nVersion == nVersion)
            return 0x80010001;
    for (int i = 0; i < 4; ++i)
    {
        Slot_14153F240* pSlot = &g_0000000141D4AE00[i];
        if (pSlot->nKey != 0 && pSlot->nId == 0)
            return Open(pSlot, nVersion, pId);
    }
    for (int i = 0; i < 4; ++i)
    {
        Slot_14153F240* pSlot = &g_0000000141D4AE00[i];
        if (pSlot->nId == 0)
            { tResultFound = Open(pSlot, nVersion, pId); break; }
    }
    
    return tResultFound;
}
