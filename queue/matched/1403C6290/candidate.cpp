struct ItemDataStrc
{
	char pad00[0x18];
	unsigned int dwItemFlags;           // +0x18
};

struct UnitStrc
{
	int dwUnitType;                     // +0x00
	char pad04[0x0C];
	ItemDataStrc* pItemData;            // +0x10
};

// ITEMS_CheckItemFlag, inlined.
inline int ITEMS_CheckItemFlag(const UnitStrc* pItem, unsigned int dwFlag)
{
	if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
	{
		return pItem->pItemData->dwItemFlags & dwFlag;
	}
	return 0;
}

// True when the item is not identified (item flag 0x10 clear). The first two parameters are unused.
// 0x00000001403C6290
bool sub_00000001403C6290(void* pUnused0, void* pUnused1, const UnitStrc* pItem)
{
	return ITEMS_CheckItemFlag(pItem, 0x10) == 0;
}
