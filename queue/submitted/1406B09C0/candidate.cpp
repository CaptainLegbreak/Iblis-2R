#include <cstring>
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

inline int RightOf(const D2UIRectStrc& tRect)
{
    const D2UIPointStrc& tSize = tRect.tSize;
    int nX = tRect.tPosition.nX;
    const int& nLeft = nX;
    return tSize.nX + nLeft;
}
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
        // Not original: the position of the last entry kept in a class of one member, which settles the registers.
        struct Position
        {
            long long n;
        } tEnd;
        tEnd.n = nLast - 1;
        const long long& nAt = tEnd.n;
        if (nItem > ppItems[nAt]->nIndex)
            return nullptr;
        const int i = nItem - nFirst;
        if (i < 0 || static_cast<unsigned long long>(static_cast<long long>(i)) >= nItems)
            return nullptr;
        return ppItems[i];
    }
    // Not original: the array seen as one of const entries, so its size is read again after a loop that compares with it.
    const D2UIRectStrc& Last() const
    {
        const Array_ScrollList<const D2UIRectStrc>& t = reinterpret_cast<const Array_ScrollList<const D2UIRectStrc>&>(tRects);
        return t.pData[t.nSize - 1];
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
inline D2UIPointStrc GetPosition(const void* pObject)
{
    return GetRectInlined(pObject).tPosition;
}
inline void CopyPoint(D2UIPointStrc& tTo, const D2UIPointStrc& tFrom)
{
    const D2UIPointStrc tPoint = tFrom;
    tTo.nX = tPoint.nX;
    tTo.nY = tPoint.nY;
}
inline void SetPoint(D2UIPointStrc& tTo, const D2UIPointStrc& tFrom)
{
    const int nX = tFrom.nX;
    const int nY = tFrom.nY;
    tTo.nX = nX;
    tTo.nY = nY;
}

// Lays the items out from one of them on, each behind the one before, moves the widgets that show them, and gives the content its
// new length; content shorter than a stretched list stands at the bottom.
// 0x00000001406B09C0
void sub_00000001406B09C0(ScrollList* pThis, int nItem)
{
    for (; static_cast<unsigned long long>(static_cast<long long>(nItem)) < pThis->tRects.nSize; ++nItem)
    {
        if (nItem == 0)
        {
            D2UIRectStrc& tRect = pThis->tRects.pData[nItem];
            CopyPoint(tRect.tPosition, GetPosition(pThis->pTemplate));
        }
        else
        {
            const D2UIPointStrc tPosition = pThis->GetItemPosition(nItem);
            CopyPoint(pThis->tRects.pData[nItem].tPosition, tPosition);
        }
        ListItem* pItem = pThis->FindShown(nItem);
        if (pItem)
        {
            const D2UIRectStrc& tRect = pThis->tRects.pData[nItem];
            SetPoint(pItem->tRect.tPosition, tRect.tPosition);
            SetPoint(pItem->tRect.tSize, tRect.tSize);
            if (pThis->tBind)
                pThis->tBind(*pItem, nItem);
        }
    }
    if (pThis->nOrientation == 2)
    {
        pThis->pContent->tRect.tSize.nY = pThis->Last().tPosition.nY + pThis->Last().tSize.nY;
        D2UIWidgetStrc* pWide = pThis->pContent;
        pWide->tRect.tSize.nX = GetRectInlined(pThis->pTemplate).tSize.nX;
        if (pThis->bStretch)
        {
            D2UIWidgetStrc* pContent = pThis->pContent;
            const D2UIWidgetStrc* pList = reinterpret_cast<const D2UIWidgetStrc*>(pThis);
            // GetRect changes nothing, which the link knew: each flag is read once.
            const bool bContentFits = pContent->bFitToParent;
            const int nContent = GetSize(pContent, bContentFits).nY;
            const bool bListFits = pList->bFitToParent;
            const int nList = GetSize(pList, bListFits).nY;
            int nTop;
            if (nContent < nList)
            {
                nTop = GetSize(pList, bListFits).nY;
                nTop -= GetSize(pContent, bContentFits).nY;
            }
            else
            {
                nTop = 0;
            }
            pContent->tRect.tPosition.nY = nTop;
        }
    }
    else
    {
        pThis->pContent->tRect.tSize.nX = RightOf(pThis->Last());
        D2UIWidgetStrc* pHigh = pThis->pContent;
        pHigh->tRect.tSize.nY = GetSize(pThis->pTemplate).nY;
    }
}
