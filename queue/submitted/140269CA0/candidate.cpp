#include <string.h>

struct Element_140267920
{
    char aData[0xC0];
};
struct Grow_0000000140268C30;
void sub_0000000140268C30(Grow_0000000140268C30* pThis, unsigned long long nCount);   // 0x0000000140268C30

struct Array_140267920
{
    Element_140267920* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bExternal : 1;

    __forceinline Element_140267920* End() { return pData + nSize; }
    __forceinline void Erase(Element_140267920* pFirst, Element_140267920* pLast)
    {
        if (pFirst != pLast)
        {
            long long nMove = End() - pLast;
            memcpy(pFirst, pLast, nMove * sizeof(Element_140267920));
            nSize = pFirst + nMove - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, End());
        else if (nCount > nSize)
        {
            sub_0000000140268C30((Grow_0000000140268C30*)this, nCount);
            Element_140267920* pLast = pData + nCount;
            for (Element_140267920* p = pData + nSize; p != pLast; ++p)
                memset(p, 0, sizeof(Element_140267920));
            nSize = nCount;
        }
    }
};
struct Owner_140269CA0
{
    void* pUnk00;                               // 0x00
    Array_140267920* pArray;                    // 0x08

    Element_140267920* Resize(const unsigned long long& nCount);
};

// Gives the array nCount elements, new ones zeroed, and returns its storage.
// 0x0000000140269CA0
Element_140267920* Owner_140269CA0::Resize(const unsigned long long& nCount)
{
    pArray->Resize(nCount);
    return pArray->pData;
}
