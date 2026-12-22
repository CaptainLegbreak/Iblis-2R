#include <cstring>

struct Element_1402A6AE0 { unsigned long long q00, q08, q10; };

struct Array;
void sub_00000001402A5900(Array* self, unsigned long long required);   // 0x00000001402A5900

struct Vector_1402A6AE0
{
    Element_1402A6AE0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    __forceinline void Erase(Element_1402A6AE0* pFirst, Element_1402A6AE0* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Element_1402A6AE0));
            nSize = pFirst + nTail - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, pData + nSize);
        else if (nCount > nSize)
        {
            sub_00000001402A5900((Array*)this, nCount);
            Element_1402A6AE0* pTo = pData + nCount;
            for (Element_1402A6AE0* p = pData + nSize; p != pTo; ++p)
                memset(p, 0, sizeof(*p));
            nSize = nCount;
        }
    }
};

struct Owner_1402A6AE0
{
    void* p00;
    Vector_1402A6AE0* pRecords;             // 0x08
};

// Sizes the record array for the count, clearing new records, and returns the first record.
// 0x00000001402A6AE0
Element_1402A6AE0* sub_00000001402A6AE0(Owner_1402A6AE0* pThis, const unsigned long long* pCount)
{
    pThis->pRecords->Resize(*pCount);
    return pThis->pRecords->pData;
}
