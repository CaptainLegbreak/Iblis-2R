typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// The records this function reads, with only the fields it reads.
struct ItemsTxt_1400C3580
{
    char unk0x00[0x134];
    short n134;                             // 0x134
    short n136;                             // 0x136
};
struct UniqueItemsTxt_1400C3580
{
    char unk0x00[0x88];
    short n88;                              // 0x88
    short n8A;                              // 0x8A
};
struct SetItemsTxt_1400C3580
{
    char unk0x00[0x86];
    short n86;                              // 0x86
    short n88;                              // 0x88
};

ItemsTxt_1400C3580* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
// iblis: differs the items record, seen here with the two shorts this caller reads
UniqueItemsTxt_1400C3580* sub_000000014009A910(uint8_t nVersion, int nId);   // 0x000000014009A910
// iblis: differs the unique items record, seen here with the two shorts this caller reads
SetItemsTxt_1400C3580* sub_000000014009A8A0(uint8_t nVersion, int nId);   // 0x000000014009A8A0
// iblis: differs the set items record, seen here with the two shorts this caller reads

enum
{
    UNIT_ITEM = 4,
    ITEMQUAL_SET = 5,
    ITEMQUAL_UNIQUE = 7,
};

struct ItemData_1400C3580
{
    int dwQualityNo;                        // 0x00
    char unk0x04[0x30];
    int dwFileIndex;                        // 0x34
};

struct Unit_1400C3580
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    ItemData_1400C3580* pItemData;          // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nTableIndex;                    // 0x1BD
};

// Reads a short value for an item: from its items record, or from its unique or set record when it has one.
// 0x00000001400C3580
int sub_00000001400C3580(Unit_1400C3580* pItem)
{
    int nValue = 0;
    uint8_t nVersion = pItem ? pItem->nTableIndex : 0;
    int nClassId = pItem ? pItem->dwClassId : -1;
    ItemsTxt_1400C3580* pItemsTxt = sub_000000014025BCE0(nVersion, nClassId);
    if (pItemsTxt && pItemsTxt->n134 > 0)
        nValue = pItemsTxt->n136;

    if (pItem && pItem->dwUnitType == UNIT_ITEM)
    {
        ItemData_1400C3580* pItemData = pItem->pItemData;
        if (pItemData && pItemData->dwQualityNo == ITEMQUAL_UNIQUE)
        {
            UniqueItemsTxt_1400C3580* pUnique = sub_000000014009A910(nVersion, pItemData->dwFileIndex);
            if (pUnique && pUnique->n88 > 0)
                nValue = pUnique->n8A;
        }
        else if (pItemData && pItemData->dwQualityNo == ITEMQUAL_SET)
        {
            SetItemsTxt_1400C3580* pSet = sub_000000014009A8A0(nVersion, pItemData->dwFileIndex);
            if (pSet && pSet->n86 > 0)
                nValue = pSet->n88;
        }
    }
    return nValue;
}
