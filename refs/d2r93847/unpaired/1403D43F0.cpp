// Adapted from D2MOO's ITEMMODS_CanItemHaveRareAffix (MIT).
struct D2UnitStrc;

struct D2RareAffixTxt
{
    unsigned char pad0000[0xe];
    unsigned short wVersion;
    short wIType[7];
    short wEType[4];
};

unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem); // 0x00000001403730D0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pItem); // 0x0000000140374660
int ITEMS_IsThrowable(D2UnitStrc* pItem); // 0x0000000140374710

// 0x00000001403D43F0
int ITEMMODS_CanItemHaveRareAffix(D2UnitStrc* pItem, D2RareAffixTxt* pRareAffixTxtRecord)
{
    if ((ITEMS_GetItemFormat(pItem) >= 100 || (!ITEMS_CheckIfStackable(pItem) && !ITEMS_IsThrowable(pItem)))
        && (pRareAffixTxtRecord->wVersion < 100 || ITEMS_GetItemFormat(pItem) >= 100))
    {
        for (int i = 0; i < 4; ++i)
        {
            if (pRareAffixTxtRecord->wEType[i] <= 0)
                break;
            if (ITEMS_CheckItemTypeId(pItem, pRareAffixTxtRecord->wEType[i]))
                return 0;
        }

        for (int i = 0; i < 7; ++i)
        {
            if (pRareAffixTxtRecord->wIType[i] <= 0)
                break;
            if (ITEMS_CheckItemTypeId(pItem, pRareAffixTxtRecord->wIType[i]))
                return 1;
        }
    }
    return 0;
}
