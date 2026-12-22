struct ItemData { char p0[0x18]; unsigned int dwFlags; };
struct Unit { int type; unsigned classId; char p8[8]; ItemData* pItemData; char p18[0x1bd - 0x18]; unsigned char version; };
struct Inventory { unsigned signature; };
struct Grid { char p[0x18]; Unit** items; };
struct GridInfo;
extern GridInfo g_0000000141995918; // 0x141995918
struct Record_14025BCE0 { char p[0x125]; unsigned char aBytes[6]; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned); // 0x000000014025BCE0
Grid* INVENTORY_GetGrid(Inventory*, int, GridInfo*); // 0x0000000140285100

inline Unit* GetSlotItem(Inventory* pInventory)
{
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_0000000141995918);
    if (!pGrid)
        return nullptr;
    return pGrid->items[3];
}

inline unsigned int CheckItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & nFlag;
    return 0;
}

// 0x140112650
void sub_0000000140112650(void* pGame, Inventory* pInventory, int bSkip, unsigned char* pOut)
{
    if (!pInventory)
        return;
    Unit* pItem = GetSlotItem(pInventory);
    if (!bSkip && pItem && !CheckItemFlag(pItem, 0x100) && !CheckItemFlag(pItem, 0x4000)) {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->version, pItem->classId);
        if (pRecord) {
            for (int i = 0; i < 6; ++i)
                pOut[i] = pRecord->aBytes[i];
        }
        return;
    }
    for (int i = 0; i < 6; ++i)
        pOut[i] = 0;
}
