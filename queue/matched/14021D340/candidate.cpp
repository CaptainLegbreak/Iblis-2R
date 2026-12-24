struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    ~String_140088E90() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
    String_140088E90& operator=(String_140088E90&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
struct D2UnitStrc;
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct Inventory_14021D340
{
    int dwSignature;                        // 0x00
    char pad04[0x40 - 0x04];
    D2UnitStrc* pCursorItem;                // 0x40
};
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
struct Widget;
void sub_00000001401F2EE0(Widget* panel);   // 0x00000001401F2EE0
struct Tooltip_14021D340;
struct Source_14021D340;
struct Option_14021D340
{
    long long nValue;                       // 0x00
    bool bSet;                              // 0x08
    Option_14021D340() : bSet(false) {}
};
Source_14021D340* sub_00000001401F38F0(Tooltip_14021D340* pTooltip, int nIndex);   // 0x00000001401F38F0
String_140088E90 sub_0000000140218930(D2UnitStrc* pItem, void* pOwner, Source_14021D340* pSource, int nMode, bool bFull, bool bCompare,
                                      void* pExtra, const Option_14021D340& tOption);   // 0x0000000140218930

struct Tooltip_14021D340
{
    char pad000[0x558];
    String_140088E90 tText;                 // 0x558
    char pad580[0x5C0 - 0x580];
    int nMode;                              // 0x5C0
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[4];
    void* pOwner;                           // 0x5D0
};

inline Inventory_14021D340* GetInventory(D2UnitStrc* pUnit)
{
    Inventory_14021D340* pInventory = (Inventory_14021D340*)sub_000000014027D6D0(pUnit);
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory;
    return nullptr;
}

inline D2UnitStrc* GetCursorItem()
{
    if (D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex))
    {
        if (Inventory_14021D340* pInventory = GetInventory(pPlayer))
            return pInventory->pCursorItem;
    }
    return nullptr;
}

// Rebuilds the item tooltip's text from the unit it points at, unless the player holds an item on the cursor.
// 0x000000014021D340
void sub_000000014021D340(Tooltip_14021D340* pTooltip)
{
    if (pTooltip->nUnitId == -1 && pTooltip->nUnitType == 6)
        return;
    D2UnitStrc* pItem = sub_000000014006DD30(pTooltip->nUnitId, pTooltip->nUnitType);
    if (!pItem)
        return;
    pTooltip->tText.clear();
    if (Source_14021D340* pSource = sub_00000001401F38F0(pTooltip, 0))
    {
        if (!GetCursorItem())
        {
            const Option_14021D340 tNone;
            const int nMode = pTooltip->nMode;
            pTooltip->tText = sub_0000000140218930(pItem, pTooltip->pOwner, pSource, nMode, true, false, nullptr, tNone);
        }
    }
    sub_00000001401F2EE0((Widget*)pTooltip);
}
