struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct List { char unk0x00[0x1C]; int nOwner; };
struct Unit;
struct ExtraData_1401D3E70
{
    char unk0x00[0x10];
    Unit* pNextItem;                        // 0x10
};
struct ItemData_1401D3E70
{
    char unk0x00[0xA0];
    ExtraData_1401D3E70 tExtraData;         // 0xA0
};
struct Inventory_1401D3E70
{
    unsigned int dwMagic;                   // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
};
struct Unit
{
    int type;                               // 0x000
    char unk0x004[0xC];
    ItemData_1401D3E70* data;               // 0x010
    char unk0x018[0x20];
    void* pDynamicPath;                     // 0x038
    char unk0x040[0x48];
    List* stats;                            // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
int IsA(void* pItem, int nType);   // 0x0000000140273980
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
struct sub_00000001402533C0_Obj;
void sub_00000001402533C0(sub_00000001402533C0_Obj* pObj);   // 0x00000001402533C0
void sub_000000014026DF10(Unit* pUnit);   // 0x000000014026DF10
struct Object_140227350;
void sub_000000014027E2A0(Object_140227350* pObject);   // 0x000000014027E2A0

inline Unit* INVENTORY_GetFirstItem(Inventory_1401D3E70* pInventory)
{
    if (!pInventory || pInventory->dwMagic != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    if (pItem->data)
    {
        ExtraData_1401D3E70* pExtraData = &pItem->data->tExtraData;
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
        sub_00000001407D0100();
        ((D2AllocatorStrc*)((char*)&allocator))->Free(pBuffer);
    }
    sub_000000014026DF10(pUnit);
    sub_000000014027E2A0((Object_140227350*)pUnit);
}

// Frees the items a unit holds, and the unit too unless it is of item type 75.
// 0x00000001401D3E70
void sub_00000001401D3E70(void* pUnused, Unit** ppUnit)
{
    Unit* pUnit = *ppUnit;
    Unit* pNext = INVENTORY_GetFirstItem((Inventory_1401D3E70*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit));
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
        sub_00000001402533C0((sub_00000001402533C0_Obj*)pUnit);
        FreeBuffers(pUnit);
    }
}
