struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    ~String_14007A040() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; sub_0000000140B3AC60()->Free(pText); } }
    String_14007A040& operator=(String_14007A040&& tOther)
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
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline D2UnitStrc* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Inventory_1401D9C10
{
    int dwSignature;                        // 0x00
    char pad04[0x40 - 0x04];
    D2UnitStrc* pCursorItem;                // 0x40
};
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
struct Widget;
void sub_00000001401B07C0(Widget* panel);   // 0x00000001401B07C0
struct Tooltip_1401D9C10;
struct Source_1401D9C10;
struct Option_1401D9C10
{
    long long nValue;                       // 0x00
    bool bSet;                              // 0x08
    Option_1401D9C10() : bSet(false) {}
};
Source_1401D9C10* sub_00000001401B10E0(Tooltip_1401D9C10* pTooltip, int nIndex);   // 0x00000001401B10E0
String_14007A040 sub_00000001401D5200(D2UnitStrc* pItem, void* pOwner, Source_1401D9C10* pSource, int nMode, bool bFull, bool bCompare,
                                      void* pExtra, const Option_1401D9C10& tOption);   // 0x00000001401D5200

struct Tooltip_1401D9C10
{
    char pad000[0x558];
    String_14007A040 tText;                 // 0x558
    char pad580[0x5C0 - 0x580];
    int nMode;                              // 0x5C0
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[4];
    void* pOwner;                           // 0x5D0
};

inline Inventory_1401D9C10* GetInventory(D2UnitStrc* pUnit)
{
    Inventory_1401D9C10* pInventory = (Inventory_1401D9C10*)sub_0000000140236970(pUnit);
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory;
    return nullptr;
}

inline D2UnitStrc* GetCursorItem()
{
    if (D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex))
    {
        if (Inventory_1401D9C10* pInventory = GetInventory(pPlayer))
            return pInventory->pCursorItem;
    }
    return nullptr;
}

// Rebuilds the item tooltip's text from the unit it points at, unless the player holds an item on the cursor.
// 0x00000001401D9C10
void sub_00000001401D9C10(Tooltip_1401D9C10* pTooltip)
{
    if (pTooltip->nUnitId == -1 && pTooltip->nUnitType == 6)
        return;
    D2UnitStrc* pItem = CLIENT_FindUnit(pTooltip->nUnitId, pTooltip->nUnitType);
    if (!pItem)
        return;
    pTooltip->tText.clear();
    if (Source_1401D9C10* pSource = sub_00000001401B10E0(pTooltip, 0))
    {
        if (!GetCursorItem())
        {
            const Option_1401D9C10 tNone;
            const int nMode = pTooltip->nMode;
            pTooltip->tText = sub_00000001401D5200(pItem, pTooltip->pOwner, pSource, nMode, true, false, nullptr, tNone);
        }
    }
    sub_00000001401B07C0((Widget*)pTooltip);
}
