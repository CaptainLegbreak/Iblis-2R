#include <new>
namespace
{
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x1A];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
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

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined(const void* pObject)
{
    const D2UIWidgetStrc* pWidget = static_cast<const D2UIWidgetStrc*>(pObject);
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

// A callable that is kept in place or, when bit 0 of its first word is set, behind a pointer.
template<class R, class... A> struct Callable
{
    struct Body
    {
        virtual void Slot0();
        virtual R Call(A&&... tArguments);  // +0x08
    };
    union
    {
        unsigned long long nWord;           // 0x00
        unsigned char nTag;                 // 0x00, bit 0
    };
    char aStorage[0x20];                    // 0x08

    explicit operator bool() const
    {
        return (nTag & 1 ? reinterpret_cast<const void*>(nWord & ~1ull) : this) != nullptr;
    }
    R operator()(A... tArguments)
    {
        Callable* pHolder = this;
        if (pHolder->nTag & 1)
            pHolder = reinterpret_cast<Callable*>(pHolder->nWord & ~1ull);
        return reinterpret_cast<Body*>(pHolder)->Call(static_cast<A&&>(tArguments)...);
    }
};

struct ScrollList;
// A list entry: a widget that shows one item of the list.
struct ListItem
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void SetVisible(bool bVisible);     // +0x48
    virtual void SetEnabled(bool bEnabled);     // +0x50
    char unk0x08[0x68];
    D2UIRectStrc tRect;                     // 0x070
    char unk0x80[0x4DC];
    int nIndex;                             // 0x55C
    char unk0x560[0x40];
    ScrollList* pList;                      // 0x5A0
};
template<class T> struct Array_ScrollList
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  the top bit marks storage it does not own
};
struct ScrollBar;
// A list that keeps only as many item widgets as fit and binds them to the items that show.
struct ScrollList
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25();
    virtual D2UIPointStrc GetItemPosition(int nItem);   // +0xD0
    virtual void Slot27();
    virtual void LayoutFrom(int nItem);     // +0xE0
    char unk0x008[0x4A];
    bool bFitToParent;                      // 0x052
    char unk0x053[0x1D];
    D2UIRectStrc tRect;                     // 0x070
    char unk0x080[0x40];
    ScrollBar* pScrollBar;                  // 0x0C0
    bool bStretch;                          // 0x0C8
    char unk0x0C9[7];
    D2UIWidgetStrc* pTemplate;              // 0x0D0
    D2UIWidgetStrc* pContent;               // 0x0D8
    int nOrientation;                       // 0x0E0
    char unk0x0E4[0x94];
    Callable<void, ListItem&, int> tBind;       // 0x178
    Callable<D2UIRectStrc, int> tMeasure;       // 0x1A0
    bool bFollow;                           // 0x1C8
    int nShown;                             // 0x1CC
    Array_ScrollList<ListItem*> tItems;     // 0x1D0
    Array_ScrollList<D2UIRectStrc> tRects;  // 0x1E8

    int Count() const { return static_cast<int>(tRects.nSize); }
    bool IsShown(int nItem) const
    {
        const int nCount = nShown;
        if (!nCount)
            return false;
        ListItem* const* ppItems = tItems.pData;
        const unsigned long long nItems = tItems.nSize;
        if (nItem < ppItems[0]->nIndex)
            return false;
        const int nLast = static_cast<int>(static_cast<unsigned long long>(nCount) < nItems ? nCount : nItems);
        return nItem <= ppItems[nLast - 1]->nIndex;
    }
};

struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0

// The rectangles' array, as its gap opener names it: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Entry_1400E3DF0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
};
struct Gap_1400E3DF0
{
    Entry_1400E3DF0* pFirst;                // 0x00
    Entry_1400E3DF0* pAssign;               // 0x08
    Entry_1400E3DF0* pLast;                 // 0x10
};
struct Vector_1400E3DF0
{
    Gap_1400E3DF0 InsertGap(Entry_1400E3DF0* pPosition);   // 0x00000001400E3DF0
};
inline void Insert(Array_ScrollList<D2UIRectStrc>& tArray, D2UIRectStrc* pAt, const D2UIRectStrc* pValue)
{
    const Gap_1400E3DF0 tGap = reinterpret_cast<Vector_1400E3DF0&>(tArray).InsertGap(reinterpret_cast<Entry_1400E3DF0*>(pAt));
    D2UIRectStrc* p = reinterpret_cast<D2UIRectStrc*>(tGap.pFirst);
    D2UIRectStrc* pAssign = reinterpret_cast<D2UIRectStrc*>(tGap.pAssign);
    for (long long n = pAssign - p; n > 0; --n)
        *p++ = *pValue;
    for (D2UIRectStrc* pLast = reinterpret_cast<D2UIRectStrc*>(tGap.pLast); pAssign != pLast; ++pAssign)
        new (pAssign) D2UIRectStrc(*pValue);
}

inline D2UIRectStrc Measure(ScrollList* pThis, int nItem)
{
    if (pThis->tMeasure)
        return pThis->tMeasure(nItem);
    return GetRectInlined(pThis->pTemplate);
}

// Puts an item into the list at a place, the end when there is none: shows one more widget when one is left, measures the
// item, binds the widgets from there on again and lays the rest out.
// 0x00000001406B0240
void sub_00000001406B0240(ScrollList* pThis, int nItem)
{
    if (nItem < 0 || nItem >= pThis->Count())
        nItem = pThis->Count();
    if (pThis->nShown < static_cast<int>(pThis->tItems.nSize))
    {
        ListItem* pNew = pThis->tItems.pData[pThis->nShown];
        pNew->SetVisible(true);
        pNew->SetEnabled(true);
        pNew->nIndex = pThis->nShown;
        pNew->pList = pThis;
        ++pThis->nShown;
    }
    {
        const D2UIRectStrc tRect = Measure(pThis, nItem);
        Insert(pThis->tRects, pThis->tRects.pData + nItem, &tRect);
    }
    if (pThis->IsShown(nItem))
    {
        int i = nItem - pThis->tItems.pData[0]->nIndex;
        int nNext = nItem;
        for (; i < pThis->nShown; ++i)
        {
            if (pThis->tBind && i < pThis->Count())
            {
                ListItem* pItem = pThis->tItems.pData[i];
                pThis->tBind(*pItem, nNext);
                pItem->nIndex = nNext;
                ++nNext;
                pItem->pList = pThis;
            }
        }
    }
    pThis->LayoutFrom(nItem);
    if (pThis->bFollow && pThis->pScrollBar)
        sub_0000000140688CF0(reinterpret_cast<Owner_688CF0*>(pThis->pScrollBar), 1.0f, true);
}
