struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    char unk0x08[0x08];
    D2ItemDataStrc* pItemData;              // 0x10
};

int sub_0000000140272840(Unit* unit);   // 0x0000000140272840
void ITEMMODS_ApplyEthereal(Unit* pItem);   // 0x00000001402D04C0

inline unsigned int ITEMS_CheckItemFlag_1402D3540(Unit* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

// 0x00000001402D3540
int sub_00000001402D3540(void* pUnused1, void* pUnused2, void* pUnused3, Unit* pItem, void* pTarget)
{
    if (!pTarget || !pItem || pItem->type != 4 || ITEMS_CheckItemFlag_1402D3540(pItem, 0x400000))
        return 0;
    if (sub_0000000140272840(pItem) || ITEMS_CheckItemFlag_1402D3540(pItem, 0x80000000))
    {
        ITEMMODS_ApplyEthereal(pItem);
        return 1;
    }
    return 0;
}
