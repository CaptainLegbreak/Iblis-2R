// iblis: std:c++17
#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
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
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x88];
    struct Text
    {
        char* pData;                        // 0x00
        unsigned long long nSize;           // 0x08
        char unk0x10[0x18];

        __forceinline void clear() { pData[0] = 0; nSize = 0; }
    };

};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_0000000140681A50();   // 0x0000000140681A50
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs the same function, seen through the types this unit names
// A widget as the class asked for, or null when it isn't one.
__forceinline Widget* Cast(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
struct String_140035890
{
    char aData[0x28];
};
struct Array_6818C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
void sub_00000001406818C0(Array_6818C0* p, const String_140035890* begin, const String_140035890* end);   // 0x00000001406818C0
// A list of strings copied from a range.
struct Strings : Array_6818C0
{
    __forceinline Strings(const String_140035890* pBegin, const String_140035890* pEnd) { pData = nullptr; nSize = 0; nCapacity = 0; sub_00000001406818C0(this, pBegin, pEnd); }
    __forceinline ~Strings() { sub_000000014005CC30((DynArray*)this); }
};
struct Array_140C6DB20;
struct InsertResult_140D1EEB0
{
    void* aResult[4];                       // 0x00

    InsertResult_140D1EEB0(const InsertResult_140D1EEB0&);
};
struct Table
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table() : nMinimum(8), nSize(0), fMaxLoad(1.0f) { pBuckets = nullptr; }
};
struct IntObjectMap_140D1EEB0 : Table
{
    InsertResult_140D1EEB0 Emplace(const unsigned char& key, Array_140C6DB20& value);   // 0x0000000140D1EEB0
};
// The ends of a tree that holds nothing.
struct Tree
{
    void* pUnused;                          // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    bool bRed;                              // 0x18
    void* pRoot;                            // 0x20
    unsigned long long nSize;               // 0x28

    __forceinline Tree() : bRed(false), nSize(0) { pRoot = nullptr; pFirst = this; pLast = this; }
};
struct Three
{
    void* a[3];                             // 0x00

    __forceinline Three() { a[0] = nullptr; a[1] = nullptr; a[2] = nullptr; }
};
struct RuleData
{
    char unk0x00[0x18];
    Tree tTree;                             // 0x18
    Three t48;                              // 0x48
    Three t60;                              // 0x60
    void* p78 = nullptr;                    // 0x78
    IntObjectMap_140D1EEB0 tNames;          // 0x80
};
struct Object_140CF2B40;
void sub_0000000140CF2B40(void* pUnused, Object_140CF2B40* pObject);   // 0x0000000140CF2B40
struct RuleDataOwner
{
    RuleData* p;                            // 0x00
    char tDelete;                           // 0x08

    __forceinline void Reset(RuleData* pNew)
    {
        RuleData* const pOld = p;
        p = pNew;
        if (pOld)
            sub_0000000140CF2B40(&tDelete, (Object_140CF2B40*)pOld);
    }
};
__forceinline RuleData* MakeRuleData()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(RuleData), 16);
    if (!pMemory)
        return nullptr;
    return new (pMemory) RuleData();
}
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct LootFilterRuleDetailsPanel : Widget
{
    // iblis: differs the widget's own members end at 0x168
    Text aNavigation[5];                    // 0x90
    int nNavigation;                        // 0x158
    char unk0x15C[0xC];
    RuleDataOwner m_ruleData;               // 0x168
    String_140035890 aNames[15];            // 0x178
    Widget* m_showRuleTypeBtn;              // 0x3D0
    Widget* m_hideRuleTypeBtn;              // 0x3D8
    Widget* m_itemListTabs;                 // 0x3E0
    Widget* m_ruleNameTextBox;              // 0x3E8
    Widget* m_backButton;                   // 0x3F0

    __forceinline void ClearNavigation()
    {
        nNavigation = 0;
        for (int i = 0; i < 5; ++i)
            aNavigation[i].clear();
    }
    void OnLoaded();
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which settles its stack and registers.
__forceinline void DroppedBuffer_140CF12C0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Looks up the panel's controls once they are loaded, and the names of the item lists.
// 0x0000000140CF12C0
void LootFilterRuleDetailsPanel::OnLoaded()
{
    DroppedBuffer_140CF12C0(3);
    m_ruleData.Reset(MakeRuleData());
    m_showRuleTypeBtn = Cast(UI_FindDescendantByName(this, "ShowBtn"), sub_000000014067B4F0);
    m_hideRuleTypeBtn = Cast(UI_FindDescendantByName(this, "HideBtn"), sub_000000014067B4F0);
    m_ruleNameTextBox = Cast(UI_FindDescendantByName(this, "RuleNameInput"), sub_0000000140681A50);
    m_backButton = Cast(UI_FindDescendantByName(this, "BackButton"), sub_000000014066C0A0);
    Widget* const pTabs = Cast(UI_FindDescendantByName(this, "ItemListTabs"), sub_0000000140668440);
    // non-original: the member is set in both branches; that puts the flag's test before the store, as the original has it
    if (!g_0000000141EBE4B7)
    {
        m_itemListTabs = pTabs;
        ClearNavigation();
    }
    else
        m_itemListTabs = pTabs;
    RuleData* const pData = m_ruleData.p;
    Strings tNames(aNames, aNames + 15);
    pData->tNames.Emplace(0x29, (Array_140C6DB20&)tNames);
}
