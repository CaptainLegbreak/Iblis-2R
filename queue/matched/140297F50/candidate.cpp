#include <cstring>

struct Element_140297C00 { unsigned char a00[0x120]; };

struct Grow_0000000140297E90
{
    Element_140297C00* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;
};
void sub_0000000140297E90(Grow_0000000140297E90* pThis, unsigned long long nCount);   // 0x0000000140297E90

struct Vector_140297F50 : Grow_0000000140297E90
{
    __forceinline void Erase(Element_140297C00* pFirst, Element_140297C00* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Element_140297C00));
            nSize = pFirst + nTail - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, pData + nSize);
        else if (nCount > nSize)
        {
            sub_0000000140297E90(this, nCount);
            Element_140297C00* pTo = pData + nCount;
            for (Element_140297C00* p = pData + nSize; p != pTo; ++p)
                memset(p, 0, sizeof(*p));
            nSize = nCount;
        }
    }
};

struct Owner_140297F50
{
    void* p00;
    Vector_140297F50* pRecords;             // 0x08
};

// Sizes the record array for the count, clearing new records, and returns the first record.
// 0x0000000140297F50
Element_140297C00* sub_0000000140297F50(Owner_140297F50* pThis, const unsigned long long* pCount)
{
    pThis->pRecords->Resize(*pCount);
    return pThis->pRecords->pData;
}
