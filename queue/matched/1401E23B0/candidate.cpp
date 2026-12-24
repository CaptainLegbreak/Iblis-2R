extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_1401E23B0(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the tree's name comes from one unit's member operator= (0x140BCACF0); 256 units call it as this plain string assign

// The string 0x140B4AD00 returns; bit 63 of the capacity marks the inline buffer.
struct String_140B4AD00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bLocal : 1;
    char aBuffer[0x10];
    ~String_140B4AD00()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
String_140B4AD00 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00

struct ItemLink_1401E23B0
{
    char pad00[0x10];
    struct Unit* pNext;                     // 0x10
};
struct ItemData
{
    char pad00[0xA0];
    ItemLink_1401E23B0 tLink;                         // 0xA0
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    char pad0C[4];
    ItemData* pItemData;                    // 0x10
};
struct Inventory_1401E23B0
{
    unsigned int dwSignature;               // 0x00
    char pad04[0xC];
    Unit* pFirstItem;                       // 0x10
};

Unit* sub_00000001401E2730();   // 0x00000001401E2730
struct Object;
int sub_00000001401E27E0(Object* o);   // 0x00000001401E27E0
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Widget;
void sub_00000001401B07C0(Widget* panel);   // 0x00000001401B07C0

inline Unit* GetNextItem(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->pItemData)
        return nullptr;
    ItemLink_1401E23B0* pLink = &pItem->pItemData->tLink;
    if (!pLink)
        return nullptr;
    return pLink->pNext;
}

inline Unit* FindItem_1401E23B0(Inventory_1401E23B0* pInventory, int nClassId)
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

// The text element that shows the count (0x140607800 rebuilds its text).
struct Label_1401E23B0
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
    void sub_0000000140607800();   // 0x0000000140607800
    char aPad08[0x80];
    char tText[0x20];                       // 0x88

    void SetText(const String_140B4AD00& tNew)
    {
        sub_00000001400648B0(tText, tNew.pData, tNew.nSize);
        sub_0000000140607800();
    }
};

struct Node_1401E23B0
{
    char pad00[0x10];
    struct Data_1401E23B0* pData;           // 0x10
};
struct Data_1401E23B0
{
    char pad00[0x9C];
    unsigned char b9C;                      // 0x9C
};

struct Panel_1401E23B0
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char pad5CC[0x600 - 0x5CC];
    Node_1401E23B0* pDefault;               // 0x608
    Unit* pItem;                            // 0x610
    char pad618[8];
    Label_1401E23B0 tLabel;                 // 0x620
};

inline void Refresh_1401E23B0(Panel_1401E23B0* self, Unit* pUnit)
{
    self->nUnitId = pUnit->id;
    self->nUnitType = Load_1401E23B0(pUnit->type);
    int nClassId = sub_00000001401E27E0((Object*)self);
    Inventory_1401E23B0* pInventory = (Inventory_1401E23B0*)sub_0000000140236970((Unit_140236970*)pUnit);
    self->pItem = FindItem_1401E23B0(pInventory, nClassId);
    Node_1401E23B0* pNode = (Node_1401E23B0*)self->pItem;
    if (!pNode)
        pNode = self->pDefault;
    unsigned char bSet = !pNode ? 0 : pNode->pData->b9C;
    Label_1401E23B0* pLabel = &self->tLabel;
    pLabel->SetHighlight(bSet);
    pLabel->SetText(sub_0000000140B4AD00(bSet));
    pLabel->Update();
    sub_00000001401B07C0((Widget*)self);
}

// Finds the player's item of the panel's class, shows whether it is set, and refreshes the panel.
// 0x00000001401E23B0
void sub_00000001401E23B0(Panel_1401E23B0* self)
{
    Unit* pUnit = sub_00000001401E2730();
    if (!pUnit)
        return;
    Refresh_1401E23B0(self, pUnit);
}
