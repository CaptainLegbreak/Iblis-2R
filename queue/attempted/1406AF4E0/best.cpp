// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
extern const char g_00000001415F6C40[];     // 0x00000001415F6C40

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
    char unk0x53[5];
    D2UIWidgetStrc** ppChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[8];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;
    D2UIRectStrc GetChildrenRect() const;   // 0x0000000140667990
    const D2UIWidgetStrc* GetChild(int nIndex) const
    {
        if (nIndex < 0 || static_cast<unsigned int>(nIndex) >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }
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
    char unk0x80[0x2B8];
    String_140035890 sText338;              // 0x338
    String_140035890 sText368;              // 0x368
    char unk0x398[0x1C0];
    bool b558;                              // 0x558
    int nIndex;                             // 0x55C
    char unk0x560[8];
    void* pOwner;                           // 0x568
    char unk0x570[0x30];
    ScrollList* pList;                      // 0x5A0

    void SetPosition(int nX, int nY)
    { for (int nOnce = 1; nOnce; --nOnce) {}
        tRect.tPosition.nY = nY;
        tRect.tPosition.nX = nX;
    }
};
template<class T> struct Array_ScrollList
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            T* pNew = (T*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(T), 0x10);
            T* pOut = pNew;
            T* pEnd = pData + nSize;
            for (T* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) T(static_cast<T&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    // Appends an entry; one that lives inside the array is found again after the storage moves.
    void PushBack(const T& tValue)
    {
        const long long nAt = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        if (static_cast<unsigned long long>(nAt) < nSize)
            pData[nSize] = pData[nAt];
        else
            pData[nSize] = tValue;
        ++nSize;
    }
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
    char unk0x0E4[0x3C];
    char aOwner120[0x4A];                   // 0x120
    bool b16A;                              // 0x16A
    char unk0x16B[9];
    float fFill;                            // 0x174  how much of its own length the content has to cover
    Callable<void, ListItem&, int> tBind;       // 0x178
    Callable<D2UIRectStrc, int> tMeasure;       // 0x1A0
    bool bFollow;                           // 0x1C8
    int nShown;                             // 0x1CC
    Array_ScrollList<ListItem*> tItems;     // 0x1D0
    Array_ScrollList<D2UIRectStrc> tRects;  // 0x1E8

};

struct Context_140667470;
struct Node_140667470;
Node_140667470* sub_0000000140667470(Context_140667470* pContext, Node_140667470* pSource, Node_140667470* pParent);   // 0x0000000140667470

inline D2UIPointStrc Packed(const D2UIPointStrc& tPoint)
{
    const D2UIPointStrc tCopy = tPoint;
    return tCopy;
}
inline bool IsFilled(const ScrollList* pList)
{
    const D2UIWidgetStrc* const pContent = pList->pContent;
    if (pList->nOrientation == 2)
    {
        const int nLength = GetRectInlined(pList).tSize.nY;
        return static_cast<float>(pContent->GetChildrenRect().tSize.nY) >= static_cast<float>(nLength) * pList->fFill;
    }
    const int nLength = GetRectInlined(pList).tSize.nX;
    return static_cast<float>(pContent->GetChildrenRect().tSize.nX) >= static_cast<float>(nLength) * pList->fFill;
}


inline bool IsUpright(const ScrollList* pList)
{
    if (pList->nOrientation == 2)
        return true;
    return false;
}

// Makes item widgets out of the template, one behind the other, until they cover the list and the margin it keeps, and hides them.
// 0x00000001406AF4E0
void sub_00000001406AF4E0(ScrollList* pThis)
{
    for (int i = 0; !IsFilled(pThis); ++i)
    {
        ListItem* pItem = reinterpret_cast<ListItem*>(sub_0000000140667470(reinterpret_cast<Context_140667470*>(pThis->pContent), reinterpret_cast<Node_140667470*>(pThis->pTemplate), reinterpret_cast<Node_140667470*>(const_cast<char*>("ListItem"))));
        pItem->pOwner = pThis->aOwner120;
        pItem->b558 = !pThis->b16A;
        if (IsUpright(pThis))
        {
            pItem->sText338.assign(g_00000001415F6C40, 0);
            pItem->sText368.assign(g_00000001415F6C40, 0);
        }
        if (i > 0)
        {
            const D2UIRectStrc tLast = GetRectInlined(pThis->pContent->GetChild(i - 1));
            const int nY = Hold2(tLast.tPosition.nY);
            int nX = tLast.tPosition.nX;
            const int nWidth = tLast.tSize.nX;
            const int nOrientation = pThis->nOrientation;
            if (nOrientation == 2)
            {
                pItem->SetPosition(tLast.tPosition.nX, Hold2(tLast.tPosition.nY) + tLast.tSize.nY);
            }
            else
            {
                if (nOrientation == 1)
                {
                    for (int nOnce = 1; nOnce; --nOnce) {}
                    nX += nWidth;
                }
                pItem->SetPosition(nX, nY);
            }
        }
        else
        {
            const D2UIRectStrc tFirst = GetRectInlined(pThis->pTemplate);
            pItem->SetPosition(tFirst.tPosition.nX, Packed(tFirst.tPosition).nY);
        }
        pThis->tItems.PushBack(pItem);
    }
    for (ListItem *const *pp = pThis->tItems.pData, *const *ppEnd = pp + pThis->tItems.nSize; pp != ppEnd; ++pp)
    {
        (*pp)->SetVisible(false);
        (*pp)->SetEnabled(false);
    }
}
