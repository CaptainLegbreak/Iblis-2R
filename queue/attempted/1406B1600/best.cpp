#include <cmath>
#include <cstring>
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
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
    float fScale;                           // 0x80

    D2UIRectStrc GetRect() const;
    D2UIPointStrc GetWorldPosition() const;     // 0x0000000140667CC0
    D2UIPointStrc GetWorldSize() const;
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

namespace
{
// Verified functions this one calls, kept in this unit so the compiler knows which registers they leave alone, as LTCG did.
// 0x0000000140189160
__declspec(noinline) static float GetWorldScale(const D2UIWidgetStrc* pWidget)
{
    return (pWidget->pParent ? GetWorldScale(pWidget->pParent) : 1.0f) * pWidget->fScale;
}
// 0x00000001401891A0
__declspec(noinline) D2UIPointStrc D2UIWidgetStrc::GetWorldSize() const
{
    const float fWorld = (pParent ? GetWorldScale(pParent) : 1.0f) * fScale;
    const D2UIPointStrc tSize = GetRectInlined(this).tSize;
    D2UIPointStrc tResult;
    tResult.nX = static_cast<int>(tSize.nX * fWorld);
    tResult.nY = static_cast<int>(tSize.nY * fWorld);
    return static_cast<const D2UIPointStrc&>(tResult);
}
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

    ListItem* FindShown(int nItem) const
    {
        const int nCount = nShown;
        if (!nCount)
            return nullptr;
        ListItem* const* ppItems = tItems.pData;
        const unsigned long long nItems = tItems.nSize;
        const int nFirst = ppItems[0]->nIndex;
        if (nItem < nFirst)
            return nullptr;
        const int nLast = static_cast<int>(static_cast<unsigned long long>(nCount) < nItems ? nCount : nItems);
        if (nItem > ppItems[nLast - 1]->nIndex)
            return nullptr;
        const int i = nItem - nFirst;
        if (i < 0 || static_cast<unsigned long long>(static_cast<long long>(i)) >= nItems)
            return nullptr;
        return ppItems[i];
    }
    bool IsShown(int nItem) const
    {
        int nNow = nShown;
        int& nCount = nNow;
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

inline D2UIPointStrc GetSize(const void* pObject)
{
    return GetRectInlined(pObject).tSize;
}
inline D2UIRectStrc GetRectInlined(const D2UIWidgetStrc* pWidget, bool bFits)
{
    if (bFits)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}
inline D2UIPointStrc GetSize(const D2UIWidgetStrc* pWidget, bool bFits)
{
    return GetRectInlined(pWidget, bFits).tSize;
}
inline D2UIPointStrc Packed(const D2UIPointStrc& tPoint)
{
    const D2UIPointStrc tCopy = tPoint;
    return tCopy;
}
struct Sides
{
    bool bBefore;
    bool bBehind;
};
// 0x00000001406AFFA0
__declspec(noinline) static int GetScrollRange(const ScrollList* pList)
{
    if (pList->nOrientation == 2)
    {
        const int nHeight = GetRectInlined(pList).tSize.nY;
        return nHeight - GetRectInlined(pList->pContent).tSize.nY;
    }
    return GetRectInlined(pList).tSize.nX - GetRectInlined(pList->pContent).tSize.nX;
}
void sub_0000000140688CF0(ScrollBar* pBar, float fRatio, bool bManual);    // 0x0000000140688CF0

// Scrolls the list so an item stands at its start (0) or at its end (1); with 2, only when the item isn't fully in view, to the
// side it is missing on.
// 0x00000001406B1600
void sub_00000001406B1600(ScrollList* pThis, int nItem, int nMode)
{
    int nOffset = 0;
    const D2UIWidgetStrc* pItem = reinterpret_cast<const D2UIWidgetStrc*>(pThis->FindShown(nItem));
    if (pItem)
    {
        if (nMode == 2)
        {
            const D2UIPointStrc tItem = Packed(pItem->GetWorldPosition());
            const D2UIPointStrc tItemSize = Packed(pItem->GetWorldSize()); for (int nOnce = 1; nOnce; --nOnce) {}
            const D2UIPointStrc tEnd(tItem.nX + tItemSize.nX - 2, tItem.nY + tItemSize.nY - 2);
            const D2UIPointStrc tStart = Packed(pItem->GetWorldPosition());
            const int nStartX = tStart.nX;
            const int nStartY = tStart.nY;
            const D2UIPointStrc tList = Packed(reinterpret_cast<const D2UIWidgetStrc*>(pThis)->GetWorldPosition());
            const int nListX = tList.nX;
            const int nListY = tList.nY;
            const D2UIPointStrc tListSize = Packed(reinterpret_cast<const D2UIWidgetStrc*>(pThis)->GetWorldSize());
            const int nWidth = tListSize.nX;
            const int nHeight = tListSize.nY;
            Sides tSides;
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (pThis->nOrientation == 2)
            {
                tSides = Sides{ nStartY < nListY, tEnd.nY > nHeight + nListY };
            }
            else
            {
                tSides = Sides{ nStartX < nListX, tEnd.nX > nWidth + nListX };
            }
            nMode = tSides.bBefore ? 0 : tSides.bBehind ? 1 : 2;
        }
    }
    else if (nMode == 2)
    {
        nMode = 0;
    }
    if (static_cast<int>(pThis->tRects.nSize) > 0 && pThis->pScrollBar && nMode != 2)
    {
        ScrollBar* const pBar = pThis->pScrollBar;
        const D2UIRectStrc tRect = pThis->tRects.pData[nItem];
        if (nMode == 0)
        {
            const D2UIPointStrc tPosition = tRect.tPosition;
            nOffset = pThis->nOrientation == 2 ? tPosition.nY : tPosition.nX;
        }
        else if (nMode == 1)
        {
            const bool bFits = pThis->bFitToParent;
            if (pThis->nOrientation == 2)
                nOffset = Hold2(tRect.tSize.nY) - GetSize(reinterpret_cast<const D2UIWidgetStrc*>(pThis), bFits).nY + tRect.tPosition.nY;
            else
                nOffset = Hold2(tRect.tSize.nX) - GetRectInlined(reinterpret_cast<const D2UIWidgetStrc*>(pThis), bFits).tSize.nX + tRect.tPosition.nX;
        }
        sub_0000000140688CF0(pBar, std::fabs(static_cast<float>(nOffset) / static_cast<float>(GetScrollRange(pThis))), true);
    }
}
