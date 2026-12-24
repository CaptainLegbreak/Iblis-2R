struct BitReader_1400E1060;
unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540

struct Guid_14022F3F0
{
    unsigned char aBytes[16];
};
struct ItemData_14022F3F0
{
    char pad00[0x1C];
    Guid_14022F3F0 tGuid;                   // 0x1C
    bool bHasGuid;                          // 0x2C
};
struct Unit_14022F3F0
{
    int type;                               // 0x00
    char pad04[0x10 - 0x04];
    ItemData_14022F3F0* pItemData;          // 0x10
};

// Reads an item's 16-byte unique id when the save has one: older versions kept two (or three) 32-bit words.
// 0x000000014022F3F0
void sub_000000014022F3F0(Unit_14022F3F0* pItem, BitReader_1400E1060* pReader, int bHasGuid, unsigned int nVersion)
{
    if (!bHasGuid)
        return;
    if (nVersion <= 0x56 || !sub_000000014075C540(pReader, 1))
        return;
    Guid_14022F3F0 tGuid;
    if (nVersion <= 0x60)
    {
        unsigned int nFirst = sub_000000014075C540(pReader, 32);
        unsigned int nSecond = sub_000000014075C540(pReader, 32);
        if (nVersion > 0x5D)
            sub_000000014075C540(pReader, 32);
        *(unsigned long long*)tGuid.aBytes = 0;
        tGuid.aBytes[8] = (unsigned char)nFirst;
        tGuid.aBytes[9] = (unsigned char)(nFirst >> 8);
        tGuid.aBytes[10] = (unsigned char)(nFirst >> 16);
        tGuid.aBytes[11] = (unsigned char)(nFirst >> 24);
        tGuid.aBytes[12] = (unsigned char)nSecond;
        tGuid.aBytes[13] = (unsigned char)(nSecond >> 8);
        tGuid.aBytes[14] = (unsigned char)(nSecond >> 16);
        tGuid.aBytes[15] = (unsigned char)(nSecond >> 24);
    }
    else
    {
        for (long long i = 0; i < 16; ++i)
            tGuid.aBytes[i] = (unsigned char)sub_000000014075C540(pReader, 8);
    }
    if (pItem && pItem->type == 4 && pItem->pItemData)
    {
        pItem->pItemData->bHasGuid = true;
        pItem->pItemData->tGuid = tGuid;
    }
}
