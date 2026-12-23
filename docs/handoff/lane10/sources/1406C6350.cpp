// Finds the "Items" dropdown list, points it at this panel's OptionSelected message and its owner widget, then
// caches the panel's current size.
namespace
{
struct D2UIPointStrc { int nX, nY; D2UIPointStrc() = default; D2UIPointStrc(int x, int y) : nX(x), nY(y) {} };
struct D2UIRectStrc { D2UIPointStrc tPosition, tSize; D2UIRectStrc() = default; D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {} };

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_000000014067EB70();   // 0x000000014067EB70

struct Heap_1406C6350
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

unsigned long long sub_00000001400649B0(const char* szName, unsigned long long nSeed);   // 0x00000001400649B0

struct D2UIWidgetStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();
    char _unk0x08[0x28];
    D2UIWidgetStrc* pParent;                    // 0x30
    char _unk0x38[0x1a];
    bool bFitToParent;                          // 0x52
    char _unk0x53[0x1d];
    D2UIRectStrc tRect;                         // 0x70
    D2UIRectStrc GetRect() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

struct D2Object140D33A80Strc;
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550

struct Message_1406C6350
{
    unsigned long long nTarget;                 // 0x00
    unsigned long long nAction;                 // 0x08
    void* pData;                                // 0x10
    bool bSet;                                  // 0x18
};

struct DropdownList_1406C6350 : D2UIWidgetStrc
{
    char _pad80[0xc0 - 0x80];
    D2UIWidgetStrc* pOwner;                     // 0xc0
    char _padC8[0xe0 - 0xc8];
    Message_1406C6350 tMessage;                 // 0xe0
    char _pad100[0x104 - 0x100];
    int nMode;                                  // 0x104
};

struct Panel_1406C6350 : D2UIWidgetStrc
{
    char _pad80[0x1a0 - 0x80];
    DropdownList_1406C6350* pItems;             // 0x1a0
    D2UIPointStrc tSize;                        // 0x1a8
};

D2UIWidgetStrc* sub_00000001406C6DF0(D2UIWidgetStrc* root);   // 0x00000001406C6DF0

__forceinline D2UIRectStrc InlineRect_1406C6350(const D2UIWidgetStrc* p)
{
    if (p->bFitToParent)
    {
        const D2UIRectStrc parent = p->pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return p->tRect;
}

// 0x00000001406C6350
void sub_00000001406C6350(Panel_1406C6350* pPanel)
{
    D2UIWidgetStrc* pFound = (D2UIWidgetStrc*)UI_FindDescendantByName((D2Object140D33A80Strc*)pPanel, "Items");
    if (pFound)
    {
        EnumType_000000014014D5A0* pWanted = sub_000000014067EB70();
        for (EnumType_000000014014D5A0* pType = pFound->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
            {
                pPanel->pItems = (DropdownList_1406C6350*)pFound;
                pPanel->pItems->nMode = 2;
                DropdownList_1406C6350* pList = pPanel->pItems;
                unsigned long long nTarget = sub_00000001400649B0("ropdownListWidgetMessage", 0xaf63f94c86021dd3ull);
                unsigned long long nAction = sub_00000001400649B0("ptionSelected", 0xaf64024c86022d1eull);
                pList->tMessage.nAction = nAction;
                pList->tMessage.nTarget = nTarget;
                void* pOld = pList->tMessage.pData;
                pList->tMessage.pData = nullptr;
                if (pOld)
                    ((Heap_1406C6350*)g_0000000141A87F18)->Free(pOld);
                pList->tMessage.bSet = true;
                DropdownList_1406C6350* pItems = pPanel->pItems;
                pItems->pOwner = sub_00000001406C6DF0(pPanel);
                goto done;
            }
        }
    }
    pPanel->pItems = nullptr;
done:
    D2UIRectStrc tRect = InlineRect_1406C6350(pPanel);
    pPanel->tSize = D2UIPointStrc(tRect.tSize.nX, tRect.tSize.nY);
}
