// iblis: std:c++17

struct D2ItemDataStrc
{
    char pad0[0x18];
    unsigned int dwItemFlags;
    char pad1[0xB4];
    void* pD0;
};

struct D2UnitStrc
{
    int dwUnitType;
    char pad0[0xC];
    D2ItemDataStrc* pItemData;
};

struct Allocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void Free(void* p);
};

extern char g_0000000141D0B100[];       // 0x0000000141D0B100
void sub_00000001407D0100();            // 0x00000001407D0100

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

// 0x000000014026DFA0
void sub_000000014026DFA0(D2UnitStrc* pItem)
{
    if (pItem)
    {
        if (pItem->dwUnitType == 4)
        {
            D2ItemDataStrc* pItemData = pItem->pItemData;
            if (pItemData->pD0)
            {
                sub_00000001407D0100();
                reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(pItemData->pD0);
                pItem->pItemData->pD0 = nullptr;
            }
        }

        ITEMS_SetItemFlag(pItem, 0x20000000, 0);
        ITEMS_SetItemFlag(pItem, 0x10000000, 0);
    }
}
