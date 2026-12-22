#include <string.h>

// A 24-byte plain element.
struct Element_140855270
{
    void* a;
    void* b;
    void* c;
};

struct Span_140855270
{
    Element_140855270* pBegin;
    Element_140855270* pEnd;
};

// Storage that hands out room for n elements as one range.
struct Storage_140855270
{
    Element_140855270* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
Span_140855270* sub_00000001408C1CD0(Storage_140855270* pStorage, Span_140855270* pResult, Element_140855270* pOld, long long nCount);   // 0x00000001408C1CD0

// std::copy of trivially copyable elements.
inline Element_140855270* Copy_140855270(const Element_140855270* pFirst, const Element_140855270* pLast, Element_140855270* pDest)
{
    long long nCount = ((const char*)pLast - (const char*)pFirst) / (long long)sizeof(Element_140855270);
    memcpy(pDest, pFirst, nCount * sizeof(Element_140855270));
    return pDest + nCount;
}

struct Owner_140855270
{
    void* pOwner;                           // 0x00
    Storage_140855270 tStorage;             // 0x08

    Owner_140855270(void* p, Span_140855270 tSource);
};

// Keeps the owner and copies the source elements into fresh storage.
// 0x0000000140855270
Owner_140855270::Owner_140855270(void* p, Span_140855270 tSource)
{
    Span_140855270 tRange = tSource;
    pOwner = p;
    tStorage.nSize = 0;
    Element_140855270* pFirst = tRange.pBegin;
    Element_140855270* pLast = tRange.pEnd;
    Span_140855270 tRoom;
    sub_00000001408C1CD0(&tStorage, &tRoom, tStorage.pData, ((char*)pLast - (char*)pFirst) / (long long)sizeof(Element_140855270));
    long long nFirst = ((char*)tRoom.pEnd - (char*)tRoom.pBegin) / (long long)sizeof(Element_140855270);
    if (nFirst)
    {
        Copy_140855270(pFirst, pFirst + nFirst, tRoom.pBegin);
        pFirst += nFirst;
    }
    Copy_140855270(pFirst, pLast, tRoom.pEnd);
}
