#include <string.h>

// A 24-byte plain element.
struct Element_1407E40C0
{
    void* a;
    void* b;
    void* c;
};

struct Span_1407E40C0
{
    Element_1407E40C0* pBegin;
    Element_1407E40C0* pEnd;
};

// Storage that hands out room for n elements as one range.
struct Storage_1407E40C0
{
    Element_1407E40C0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
Span_1407E40C0* sub_00000001408507D0(Storage_1407E40C0* pStorage, Span_1407E40C0* pResult, Element_1407E40C0* pOld, long long nCount);   // 0x00000001408507D0

// std::copy of trivially copyable elements.
inline Element_1407E40C0* Copy_1407E40C0(const Element_1407E40C0* pFirst, const Element_1407E40C0* pLast, Element_1407E40C0* pDest)
{
    long long nCount = ((const char*)pLast - (const char*)pFirst) / (long long)sizeof(Element_1407E40C0);
    memcpy(pDest, pFirst, nCount * sizeof(Element_1407E40C0));
    return pDest + nCount;
}

struct Owner_1407E40C0
{
    void* pOwner;                           // 0x00
    Storage_1407E40C0 tStorage;             // 0x08

    Owner_1407E40C0(void* p, Span_1407E40C0 tSource);
};

// Keeps the owner and copies the source elements into fresh storage.
// 0x00000001407E40C0
Owner_1407E40C0::Owner_1407E40C0(void* p, Span_1407E40C0 tSource)
{
    Span_1407E40C0 tRange = tSource;
    pOwner = p;
    tStorage.nSize = 0;
    Element_1407E40C0* pFirst = tRange.pBegin;
    Element_1407E40C0* pLast = tRange.pEnd;
    Span_1407E40C0 tRoom;
    sub_00000001408507D0(&tStorage, &tRoom, tStorage.pData, ((char*)pLast - (char*)pFirst) / (long long)sizeof(Element_1407E40C0));
    long long nFirst = ((char*)tRoom.pEnd - (char*)tRoom.pBegin) / (long long)sizeof(Element_1407E40C0);
    if (nFirst)
    {
        Copy_1407E40C0(pFirst, pFirst + nFirst, tRoom.pBegin);
        pFirst += nFirst;
    }
    Copy_1407E40C0(pFirst, pLast, tRoom.pEnd);
}
