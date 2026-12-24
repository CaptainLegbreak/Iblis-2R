// Tells whether an item fits a body location: the location is folded (11 and 12 to 4 and 5) and compared with the two
// body locations of the item's type; for a monster owner and a weapon slot (4 or 5) the monster's two item-type
// limits decide which of the two locations count.

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    uint32_t dwUnitType;                    // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x008[0x1BD - 0x008];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_14025BCE0
{
    char _unk0x000[0x12E];
    short nType;                            // 0x12E
};

struct ItemTypeRecord
{
    char _unk0x00[0x0A];
    uint8_t nBodyLoc1;                      // 0x0A
    uint8_t nBodyLoc2;                      // 0x0B
};

struct Record_14006CAE0
{
    char _unk0x00[0x80];
    short nItemType1;                       // 0x80
    short nItemType2;                       // 0x82
};

Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(uint8_t nVersion, int nId);   // 0x000000014026DAD0
int sub_0000000140273980(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980

// 0x000000014031F5F0
bool sub_000000014031F5F0(D2UnitStrc** ppOwner, D2UnitStrc* pItem, int nBodyLoc)
{
    int nItemType2 = -1;
    uint8_t nBodyLoc1;
    uint8_t nBodyLoc2;
    ItemTypeRecord* pItemType;
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
        int nType = nItemType2;
        if (pRecord)
        {
            nType = pRecord->nType;
        }
        pItemType = sub_000000014026DAD0(pItem->nVersion, nType);
        if (pItemType)
        {
            nBodyLoc1 = pItemType->nBodyLoc1;
            nBodyLoc2 = pItemType->nBodyLoc2;
            goto have_locs;
        }
    }
    nBodyLoc1 = 0;
    nBodyLoc2 = 0;
have_locs:

    if (!nBodyLoc)
    {
        return false;
    }

    if (nBodyLoc >= 11)
    {
        nBodyLoc = (nBodyLoc == 12) + 4;
    }

    D2UnitStrc* pOwner = *ppOwner;
    if (pOwner && pOwner->dwUnitType == 1 && (nBodyLoc == 4 || nBodyLoc == 5))
    {
        int nItemType1 = -1;
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pOwner->nVersion, pOwner->dwClassId);
        if (pMonStats)
        {
            nItemType1 = pMonStats->nItemType1;
            nItemType2 = pMonStats->nItemType2;
        }

        const bool bFirst = nItemType1 != -1 && sub_0000000140273980(pItem, nItemType1);
        const bool bSecond = nItemType2 != -1 && sub_0000000140273980(pItem, nItemType2);
        if (bFirst)
        {
            if (bSecond)
            {
                return nBodyLoc1 == nBodyLoc || nBodyLoc2 == nBodyLoc;
            }
            return nBodyLoc1 == nBodyLoc;
        }
        if (bSecond)
        {
            return nBodyLoc2 == nBodyLoc;
        }
        return false;
    }

    return nBodyLoc1 == nBodyLoc || nBodyLoc2 == nBodyLoc;
}
