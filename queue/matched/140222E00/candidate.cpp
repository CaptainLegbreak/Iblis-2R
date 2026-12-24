#include <string.h>

struct Element_140220A40
{
    char aData[0xC0];
};
struct Grow_0000000140221D50;
void sub_0000000140221D50(Grow_0000000140221D50* pThis, unsigned long long nCount);   // 0x0000000140221D50

struct Array_140220A40
{
    Element_140220A40* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bExternal : 1;

    __forceinline Element_140220A40* End() { return pData + nSize; }
    __forceinline void Erase(Element_140220A40* pFirst, Element_140220A40* pLast)
    {
        if (pFirst != pLast)
        {
            long long nMove = End() - pLast;
            memcpy(pFirst, pLast, nMove * sizeof(Element_140220A40));
            nSize = pFirst + nMove - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, End());
        else if (nCount > nSize)
        {
            sub_0000000140221D50((Grow_0000000140221D50*)this, nCount);
            Element_140220A40* pLast = pData + nCount;
            for (Element_140220A40* p = pData + nSize; p != pLast; ++p)
                memset(p, 0, sizeof(Element_140220A40));
            nSize = nCount;
        }
    }
};
struct Owner_140222E00
{
    void* pUnk00;                               // 0x00
    Array_140220A40* pArray;                    // 0x08

    Element_140220A40* Resize(const unsigned long long& nCount);
};

// Gives the array nCount elements, new ones zeroed, and returns its storage.
// 0x0000000140222E00
Element_140220A40* Owner_140222E00::Resize(const unsigned long long& nCount)
{
    pArray->Resize(nCount);
    return pArray->pData;
}
