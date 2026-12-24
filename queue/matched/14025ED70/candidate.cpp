#include <cstring>

struct Element_14025ED70 { unsigned long long q00, q08, q10; };

struct Array;
void sub_000000014025DBB0(Array* self, unsigned long long required);   // 0x000000014025DBB0

struct Vector_14025ED70
{
    Element_14025ED70* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    __forceinline void Erase(Element_14025ED70* pFirst, Element_14025ED70* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Element_14025ED70));
            nSize = pFirst + nTail - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, pData + nSize);
        else if (nCount > nSize)
        {
            sub_000000014025DBB0((Array*)this, nCount);
            Element_14025ED70* pTo = pData + nCount;
            for (Element_14025ED70* p = pData + nSize; p != pTo; ++p)
                memset(p, 0, sizeof(*p));
            nSize = nCount;
        }
    }
};

struct Owner_14025ED70
{
    void* p00;
    Vector_14025ED70* pRecords;             // 0x08
};

// Sizes the record array for the count, clearing new records, and returns the first record.
// 0x000000014025ED70
Element_14025ED70* sub_000000014025ED70(Owner_14025ED70* pThis, const unsigned long long* pCount)
{
    pThis->pRecords->Resize(*pCount);
    return pThis->pRecords->pData;
}
