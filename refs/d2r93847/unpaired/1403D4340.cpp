struct D2ItemTypeFilterTxt
{
    unsigned char padding[0x6A];
    short aIncludedTypes[7];
    short aExcludedTypes[5];
};

int ITEMS_CheckItemTypeIdByItemId(unsigned char nDataSet, unsigned int nItemId, int nTargetType); // 0x0000000140373A60

// 0x00000001403D4340
bool ITEMMODS_CanItemIdHaveAffix(unsigned char nDataSet, unsigned int nItemId, const D2ItemTypeFilterTxt* pTypes)
{
    const short* pType = pTypes->aExcludedTypes;
    for (int i = 0; i < 5; ++i, ++pType)
    {
        const short nType = *pType;
        if (nType <= 0)
            break;
        if (ITEMS_CheckItemTypeIdByItemId(nDataSet, nItemId, nType))
            return false;
    }

    pType = pTypes->aIncludedTypes;
    for (int i = 0; i < 7; ++i, ++pType)
    {
        const short nType = *pType;
        if (nType <= 0)
            break;
        if (ITEMS_CheckItemTypeIdByItemId(nDataSet, nItemId, nType))
            return true;
    }
    return false;
}
