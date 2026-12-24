struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct List { char unk0x00[0x1C]; int nOwner; };
struct Unit;
struct ExtraData_140191A50
{
    char unk0x00[0x10];
    Unit* pNextItem;                        // 0x10
};
struct ItemData_140191A50
{
    char unk0x00[0xA0];
    ExtraData_140191A50 tExtraData;         // 0xA0
};
struct Inventory_140191A50
{
    unsigned int dwMagic;                   // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
};
struct Unit
{
    int type;                               // 0x000
    char unk0x004[0xC];
    ItemData_140191A50* data;               // 0x010
    char unk0x018[0x20];
    void* pDynamicPath;                     // 0x038
    char unk0x040[0x48];
    List* stats;                            // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
int IsA(void* pItem, int nType);   // 0x000000014022CD00
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x000000014020D610
struct sub_000000014020D770_Obj;
void sub_000000014020D770(sub_000000014020D770_Obj* pObj);   // 0x000000014020D770
void sub_0000000140226FD0(Unit* pUnit);   // 0x0000000140226FD0
struct Object_140227350;
void sub_0000000140237350(Object_140227350* pObject);   // 0x0000000140237350

inline Unit* INVENTORY_GetFirstItem(Inventory_140191A50* pInventory)
{
    if (!pInventory || pInventory->dwMagic != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    if (pItem->data)
    {
        ExtraData_140191A50* pExtraData = &pItem->data->tExtraData;
        if (pExtraData)
            return pExtraData->pNextItem;
    }
    return nullptr;
}
inline void FreeBuffers(Unit* pUnit)
{
    void* pBuffer = pUnit->pDynamicPath;
    if (pBuffer)
    {
        sub_000000014075F1C0();
        ((D2AllocatorStrc*)((char*)&allocator))->Free(pBuffer);
    }
    sub_0000000140226FD0(pUnit);
    sub_0000000140237350((Object_140227350*)pUnit);
}

// Frees the items a unit holds, and the unit too unless it is of item type 75.
// 0x0000000140191A50
void sub_0000000140191A50(void* pUnused, Unit** ppUnit)
{
    Unit* pUnit = *ppUnit;
    Unit* pNext = INVENTORY_GetFirstItem((Inventory_140191A50*)sub_0000000140236970((Unit_140236970*)pUnit));
    while (pNext && pNext->type == 4)
    {
        Unit* pItem = pNext;
        pNext = INVENTORY_GetNextItem(pItem);
        if (pItem->stats)
        {
            if (pItem->stats->nOwner < 0)
                STATLIST_FreeStatList(pItem->tableIndex, pItem->stats);
            pItem->stats = nullptr;
        }
        FreeBuffers(pItem);
    }
    if (!IsA(pUnit, 0x4B))
    {
        sub_000000014020D770((sub_000000014020D770_Obj*)pUnit);
        FreeBuffers(pUnit);
    }
}
