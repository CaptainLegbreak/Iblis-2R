extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_140226130(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the tree's name comes from one unit's member operator= (0x140C46120); 256 units call it as this plain string assign

// The string 0x140BC5040 returns; bit 63 of the capacity marks the inline buffer.
struct String_140BC5040
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bLocal : 1;
    char aBuffer[0x10];
    ~String_140BC5040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040

struct ItemLink_140226130
{
    char pad00[0x10];
    struct Unit* pNext;                     // 0x10
};
struct ItemData
{
    char pad00[0xA0];
    ItemLink_140226130 tLink;                         // 0xA0
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    char pad0C[4];
    ItemData* pItemData;                    // 0x10
};
struct Inventory_140226130
{
    unsigned int dwSignature;               // 0x00
    char pad04[0xC];
    Unit* pFirstItem;                       // 0x10
};

Unit* sub_00000001402264B0();   // 0x00000001402264B0
struct Object;
int sub_0000000140226550(Object* o);   // 0x0000000140226550
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Widget;
void sub_00000001401F2EE0(Widget* panel);   // 0x00000001401F2EE0

inline Unit* GetNextItem(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->pItemData)
        return nullptr;
    ItemLink_140226130* pLink = &pItem->pItemData->tLink;
    if (!pLink)
        return nullptr;
    return pLink->pNext;
}

inline Unit* FindItem_140226130(Inventory_140226130* pInventory, int nClassId)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    for (Unit* pItem = pInventory->pFirstItem; pItem; pItem = GetNextItem(pItem))
    {
        if (nClassId == pItem->classId)
            return pItem;
    }
    return nullptr;
}

// The text element that shows the count (0x1406770C0 rebuilds its text).
struct Label_140226130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetHighlight(bool bOn);
    void sub_00000001406770C0();   // 0x00000001406770C0
    char aPad08[0x80];
    char tText[0x20];                       // 0x88

    void SetText(const String_140BC5040& tNew)
    {
        sub_0000000140069E00(tText, tNew.pData, tNew.nSize);
        sub_00000001406770C0();
    }
};

struct Node_140226130
{
    char pad00[0x10];
    struct Data_140226130* pData;           // 0x10
};
struct Data_140226130
{
    char pad00[0x9C];
    unsigned char b9C;                      // 0x9C
};

struct Panel_140226130
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[0x608 - 0x5CC];
    Node_140226130* pDefault;               // 0x608
    Unit* pItem;                            // 0x610
    char pad618[8];
    Label_140226130 tLabel;                 // 0x620
};

inline void Refresh_140226130(Panel_140226130* self, Unit* pUnit)
{
    self->nUnitId = pUnit->id;
    self->nUnitType = Load_140226130(pUnit->type);
    int nClassId = sub_0000000140226550((Object*)self);
    Inventory_140226130* pInventory = (Inventory_140226130*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    self->pItem = FindItem_140226130(pInventory, nClassId);
    Node_140226130* pNode = (Node_140226130*)self->pItem;
    if (!pNode)
        pNode = self->pDefault;
    unsigned char bSet = !pNode ? 0 : pNode->pData->b9C;
    Label_140226130* pLabel = &self->tLabel;
    pLabel->SetHighlight(bSet);
    pLabel->SetText(sub_0000000140BC5040(bSet));
    pLabel->Update();
    sub_00000001401F2EE0((Widget*)self);
}

// Finds the player's item of the panel's class, shows whether it is set, and refreshes the panel.
// 0x0000000140226130
void sub_0000000140226130(Panel_140226130* self)
{
    Unit* pUnit = sub_00000001402264B0();
    if (!pUnit)
        return;
    Refresh_140226130(self, pUnit);
}
