// Rebuilds the flat list of rows of the loot filter's item panel: an empty row first, then each group, its categories and
// their items as far as they are unfolded, and asks the panel to refresh its list.
#include <new>
#include "D2Assert.h"

using U64 = unsigned long long;

struct D2DataTablesStrc
{
    char pad0000[0x1328];
    int nLootFilterRows;                    // 0x1328
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Element_1400850D0;
struct Array_1400850D0;
void sub_00000001400850D0(Array_1400850D0* pThis, U64 nRequired);   // 0x00000001400850D0
struct Array;
void sub_000000014025BDC0(Array* self);   // 0x000000014025BDC0

template <typename T>
struct Vector_140C9ACA0
{
    T* pData;                               // 0x00
    U64 nCount;                             // 0x08
    U64 nCapacity : 63;                     // 0x10
    U64 bNotOwned : 1;

    void Reserve(U64 nRequired) { sub_00000001400850D0(reinterpret_cast<Array_1400850D0*>(this), nRequired); }
    void ShrinkToFit() { sub_000000014025BDC0(reinterpret_cast<Array*>(this)); }
    void Clear() { nCount = 0; }
    void PushBack(const T& tValue)
    {
        const U64 nIndex = &tValue - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        T* pTo = pData + nCount;
        if (nIndex < nCount)
            new (pTo) T(pData[nIndex]);
        else
            new (pTo) T(tValue);
        ++nCount;
    }
};

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;              // 0x00
    RBNode_1407AFBB0* pLeft;                // 0x08
    RBNode_1407AFBB0* pRight;               // 0x10
    char nColor;                            // 0x18 (0 red, 1 black)
};

template <typename T>
struct Tree_140C9ACA0
{
    struct Node : RBNode_1407AFBB0
    {
        void* pKey;                         // 0x20
        T tValue;                           // 0x28
    };
    struct Iterator
    {
        RBNode_1407AFBB0* pNode;

        T& operator*() const { return static_cast<Node*>(pNode)->tValue; }
        bool operator!=(const Iterator& tOther) const { return pNode != tOther.pNode; }
        Iterator& operator++()
        {
            RBNode_1407AFBB0* pFrom = pNode;
            if (pFrom->pRight)
            {
                pNode = pFrom->pRight;
                while (pNode->pLeft)
                    pNode = pNode->pLeft;
            }
            else
            {
                RBNode_1407AFBB0* pUp = pFrom->pParent;
                while (pFrom == pUp->pRight)
                {
                    pFrom = pUp;
                    pUp = pUp->pParent;
                }
                pNode = pFrom->pRight != pUp ? pUp : pFrom;
            }
            return *this;
        }
    };

    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    U64 nCount;                             // 0x20

    Iterator begin() { return { pLeftmost }; }
    Iterator end() { return { reinterpret_cast<RBNode_1407AFBB0*>(this) }; }
};

struct Row_140C9ACA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsUnfolded();              // 0x28
    virtual void Slot6();
    virtual void Slot7();
    virtual U64 GetCount();                 // 0x40
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SetIndex(unsigned char nIndex);   // 0x60
    virtual int GetId();                    // 0x68
};

struct GroupInfo_140C9ACA0
{
    char pad00[8];
    bool IsKept() const { return n08 != 0; }
    unsigned char n08;                               // 0x08
    char pad09;
    bool bFiltered;                         // 0x0A
};

struct Item_140C9ACA0 : Row_140C9ACA0
{
    char pad08[0x50];
};

struct Category_140C9ACA0 : Row_140C9ACA0
{
    void* unk08;                            // 0x08
    GroupInfo_140C9ACA0* pInfo;             // 0x10
    char pad18[0x30];
    Item_140C9ACA0* pItems;                 // 0x48
};

struct Group_140C9ACA0 : Row_140C9ACA0
{
    void* unk08;                            // 0x08
    GroupInfo_140C9ACA0* pInfo;             // 0x10
    char pad18[0x30];
    Tree_140C9ACA0<Category_140C9ACA0> tCategories;   // 0x48
};

struct Owner_140119F30
{
    char pad00[0xA8];
    U64 nCount;                             // 0xA8
};
bool sub_0000000140119F30(Owner_140119F30* pOwner, int nKey);   // 0x0000000140119F30

struct Panel_140C9ACA0
{
    Owner_140119F30* pOwner;                // 0x00
    void* unk08;                            // 0x08
    bool IsAll() const { return nMode == 0; }
    int nMode;                              // 0x10
    Tree_140C9ACA0<Group_140C9ACA0> tGroups;   // 0x18
    Vector_140C9ACA0<Row_140C9ACA0*> tRows; // 0x40
};

U64 sub_000000014005FAB0(const char*, U64);   // 0x000000014005FAB0

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Dispatch(void* pMessage);   // 0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Heap_140C84170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

// A UI message: target and action names (hashed), and a payload it owns.
struct Message_140C9ACA0
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140C9ACA0(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_000000014005FAB0(szAction, nActionSeed);
        const U64 nTargetValue = sub_000000014005FAB0(szTarget, nTargetSeed);
        nAction = nActionValue;
        pData = nullptr;
        bOwned = true;
        nTarget = nTargetValue;
    }
    ~Message_140C9ACA0()
    {
        if (pData)
            reinterpret_cast<Heap_140C84170*>(g_0000000141998D18)->Free(pData);
    }
};

// 0x0000000140C9ACA0
void sub_0000000140C9ACA0(Panel_140C9ACA0* pPanel)
{
    Vector_140C9ACA0<Row_140C9ACA0*>& tRows = pPanel->tRows;
    tRows.Clear();
    tRows.Reserve(DATATBLS_GetDataTables(g_0000000141C78ABF)->nLootFilterRows);
    const bool bMode = pPanel->IsAll();
    pPanel->tRows.PushBack(nullptr);
    for (auto it = pPanel->tGroups.begin(); it != pPanel->tGroups.end(); ++it)
    {
        Group_140C9ACA0& tGroup = *it;
        if (tGroup.pInfo && tGroup.pInfo->IsKept() != bMode)
            continue;
        pPanel->tRows.PushBack(&tGroup);
        if (!tGroup.IsUnfolded())
            continue;
        for (Category_140C9ACA0& tCategory : tGroup.tCategories)
        {
            pPanel->tRows.PushBack(&tCategory);
            if (!tCategory.IsUnfolded())
                continue;
            int nShown = 0;
            for (int i = 0; i < tCategory.GetCount(); ++i)
            {
                Row_140C9ACA0* pItem = &tCategory.pItems[(unsigned short)i];
                if (!pItem)
                    continue;
                if (tCategory.pInfo->bFiltered)
                {
                    Owner_140119F30* pOwner = pPanel->pOwner;
                    if (pOwner->nCount && !sub_0000000140119F30(pOwner, pItem->GetId()))
                        continue;
                }
                pItem->SetIndex(nShown);
                pPanel->tRows.PushBack(pItem);
                ++nShown;
            }
        }
    }
    pPanel->tRows.ShrinkToFit();
    Message_140C9ACA0 tMessage("ootFilterItemPanelMessage", 0xAF64014C86022B6Bull, "efreshList", 0xAF640F4C86024335ull);
    if (g_0000000141E076A8)
        g_0000000141E076A8->Dispatch(&tMessage);
}
