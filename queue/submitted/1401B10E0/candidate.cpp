struct Point
{
    int x;                                  // 0x00
    int y;                                  // 0x04

    Point() : x(-1), y(-1) {}
    Point(int nX, int nY) : x(nX), y(nY) {}
};
#pragma pack(push, 4)
struct InventoryItemWidget
{
    virtual void v000();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual Point GetCellAt(Point tMouse);          // 0x090
    virtual void v098();
    virtual void v0A0();
    virtual void v0A8();
    virtual void v0B0();
    virtual void v0B8();
    virtual void* GetItemAt(Point* pCell);                        // 0x0C0

    char pad008[0x53C];
    Point tCell;                            // 0x544
};
#pragma pack(pop)
struct WidgetManager
{
    char pad000[0x178];
    InventoryItemWidget* pHovered;          // 0x178
    char pad180[0x10];
    InventoryItemWidget* pFocused;          // 0x190
};
struct UI
{
    char pad000[0xD0];
    WidgetManager* group;                // 0x0D0
};
struct D2UnitStrc;
struct D2InventoryStrc
{
    unsigned int dwSignature;                    // 0x00
    char pad04[0x3C];
    void* pCursorItem;                      // 0x40
};
struct UnitHashTable_140067470
{
    void* aBuckets[128];
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern Point g_0000000141DEBB30;   // 0x0000000141DEBB30
// iblis: differs the mouse position is the x and y pair at this address, read here as one eight-byte value
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE6C;   // 0x0000000141DEBE6C
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern UnitHashTable_140067470 g_141DCF310[6];   // 0x0000000141DCF310
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs this unit declares it on its own view of the same types
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types

// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_1401D87B0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_1401D87B0
{
    Flag_1401D87B0* pFlag;                  // 0x00
};

struct Value_1401D87B0
{
    char unk0x00[0x10];
    Holder_1401D87B0* pHolder;              // 0x10
};

struct Node_1401D87B0
{
    Node_1401D87B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1401D87B0* pValue;                // 0x10
};

struct Registry_1401D87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401D87B0** ppBuckets;             // 0x08
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

inline Node_1401D87B0** FindLink_1401D87B0(Registry_1401D87B0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_1401D87B0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_1401D87B0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

static __declspec(noinline) bool sub_00000001401D87B0();

// 0x00000001401D87B0
bool sub_00000001401D87B0()
{
    Registry_1401D87B0* pRegistry = static_cast<Registry_1401D87B0*>(g_0000000141E076B0);
    if (!pRegistry->ppBuckets)
        return false;
    Node_1401D87B0* pNode = *FindLink_1401D87B0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_1401D87B0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

static __forceinline bool IsHovered(const InventoryItemWidget* pWidget) { return g_0000000141E076A8->group->pHovered == pWidget; }
static __forceinline bool IsFocused(const InventoryItemWidget* pWidget) { return g_0000000141E076A8->group->pFocused == pWidget; }
static __forceinline Point GetMousePosition() { return g_0000000141DEBB30; }
static __forceinline void* INVENTORY_GetCursorItem(void* pInventoryIn)
{
    if (!pInventoryIn)
        return nullptr;
    D2InventoryStrc* pInventory = (D2InventoryStrc*)pInventoryIn;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
static __forceinline void* GetCursorItem()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    return pPlayer ? INVENTORY_GetCursorItem(sub_0000000140236970(pPlayer)) : nullptr;
}
static __forceinline D2UnitStrc* GetTargetItem()
{
    return g_0000000141DEBE64 == 2 ? sub_0000000140067470(&g_141DCF310[4], g_0000000141DEBE6C & 0x7F, g_0000000141DEBE6C, 4) : nullptr;
}

// Finds the item under the mouse, or under the focused cell with a controller, and gives the cell it was found from.
// 0x00000001401B10E0
void* sub_00000001401B10E0(InventoryItemWidget* pWidget, Point* pCell)
{
    void* pItem = nullptr;
    Point tResult;
    Point tCell;
    bool bMouse = IsHovered(pWidget) && !sub_00000001401D87B0();
    if (g_0000000141DEBB2D)
        bMouse = false;
    if (bMouse)
    {
        tCell = pWidget->GetCellAt(GetMousePosition());
    }
    else if (IsFocused(pWidget))
    {
        tCell = pWidget->tCell;
    }
    if (tCell.x != -1 && tCell.y != -1)
    {
        if (GetCursorItem())
        {
            void* pFound = pWidget->GetItemAt(&tCell);
            if (GetTargetItem())
                pItem = pFound;
            tResult = tCell;
        }
        else
        {
            pItem = pWidget->GetItemAt(&tCell);
            if (pItem)
                tResult = tCell;
        }
    }
    if (pCell)
        *pCell = tResult;
    return pItem;
}
