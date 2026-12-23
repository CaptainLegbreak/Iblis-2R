#include <cstring>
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
        Body* const pBody = nTag & 1 ? reinterpret_cast<Body*>(nWord & ~1ull) : reinterpret_cast<Body*>(this);
        return pBody->Call(static_cast<A&&>(tArguments)...);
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

struct FlatRect
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    FlatRect() {}
    FlatRect(const FlatRect& t) : nX(t.nX), nY(t.nY), nWidth(t.nWidth), nHeight(t.nHeight) {}
};
inline void MeasureInto(ScrollList* pThis, int nItem, FlatRect* pRect)
{
    new (pRect) D2UIRectStrc(pThis->tMeasure(nItem));
}
inline void GetRectInto(const D2UIWidgetStrc* pWidget, FlatRect* pRect)
{
    new (pRect) D2UIRectStrc(pWidget->GetRect());
}

inline void SwapItems(ListItem** ppFirst, ListItem** ppSecond)
{
    ListItem* pOld = *ppFirst;
    *ppFirst = *ppSecond;
    *ppSecond = pOld;
}

// Shows one more item before the first one that shows: moves the widget behind the last one that shows to the front, binds it to
// the item before, and puts it above (or left of) the widget that was first.
// 0x00000001406B0E20
void sub_00000001406B0E20(ScrollList* pThis)
{
    int nSlot = static_cast<int>(pThis->tItems.nSize) - 1;
    int nFirst = pThis->tItems.pData[0]->nIndex;
    int nMoves = pThis->tItems.pData[pThis->tItems.nSize - 1]->nIndex - nFirst;
    do
    {
        SwapItems(&pThis->tItems.pData[nSlot], &pThis->tItems.pData[nSlot - 1]);
        --nSlot;
        --nMoves;
    } while (nMoves > 0);
    --nFirst;
    ListItem* pFront = pThis->tItems.pData[0];
    pFront->nIndex = nFirst;
    pFront->pList = pThis;
    int nX;
    int nY;
    int nWidth;
    int nHeight;
    {
        const D2UIRectStrc tNext = GetRectInlined(pThis->tItems.pData[1]);
        nX = tNext.tPosition.nX;
        nY = tNext.tPosition.nY;
        nWidth = tNext.tSize.nX;
        nHeight = tNext.tSize.nY;
    }
    if (pThis->tMeasure)
    {
        if (pThis->nOrientation == 2)
        {
            const D2UIRectStrc tSize = pThis->tMeasure(nFirst);
            nY -= tSize.tSize.nY;
        }
        else
        {
            const D2UIRectStrc tSize = pThis->tMeasure(nFirst);
            nX -= tSize.tSize.nX;
        }
    }
    else
    {
        if (pThis->nOrientation == 2)
            nY -= nHeight;
        else
            nX -= nWidth;
    }
    ListItem* pItem = pThis->tItems.pData[nSlot];
    pItem->tRect.tPosition.nX = nX;
    pItem->tRect.tPosition.nY = nY;
    if (pThis->tMeasure)
    {
        const D2UIRectStrc tSize = pThis->tMeasure(nFirst);
        ListItem* pSized = pThis->tItems.pData[nSlot];
        const int nNewWidth = tSize.tSize.nX;
        const int nNewHeight = tSize.tSize.nY;
        pSized->tRect.tSize.nX = nNewWidth;
        pSized->tRect.tSize.nY = nNewHeight;
    }
}
