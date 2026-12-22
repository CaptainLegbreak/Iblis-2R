struct BitReader_1400FD2E0;
unsigned int sub_00000001407CD480(BitReader_1400FD2E0* pReader, int nBits);   // 0x00000001407CD480

struct Guid_1402760C0
{
    unsigned char aBytes[16];
};
struct ItemData_1402760C0
{
    char pad00[0x1C];
    Guid_1402760C0 tGuid;                   // 0x1C
    bool bHasGuid;                          // 0x2C
};
struct Unit_1402760C0
{
    int type;                               // 0x00
    char pad04[0x10 - 0x04];
    ItemData_1402760C0* pItemData;          // 0x10
};

// Reads an item's 16-byte unique id when the save has one: older versions kept two (or three) 32-bit words.
// 0x00000001402760C0
void sub_00000001402760C0(Unit_1402760C0* pItem, BitReader_1400FD2E0* pReader, int bHasGuid, unsigned int nVersion)
{
    if (!bHasGuid)
        return;
    if (nVersion <= 0x56 || !sub_00000001407CD480(pReader, 1))
        return;
    Guid_1402760C0 tGuid;
    if (nVersion <= 0x60)
    {
        unsigned int nFirst = sub_00000001407CD480(pReader, 32);
        unsigned int nSecond = sub_00000001407CD480(pReader, 32);
        if (nVersion > 0x5D)
            sub_00000001407CD480(pReader, 32);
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
            tGuid.aBytes[i] = (unsigned char)sub_00000001407CD480(pReader, 8);
    }
    if (pItem && pItem->type == 4 && pItem->pItemData)
    {
        pItem->pItemData->bHasGuid = true;
        pItem->pItemData->tGuid = tGuid;
    }
}
