#include <cstring>

struct Element_1402E1B70 { unsigned char a00[0x120]; };

struct Grow_00000001402E1E00
{
    Element_1402E1B70* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;
};
void sub_00000001402E1E00(Grow_00000001402E1E00* pThis, unsigned long long nCount);   // 0x00000001402E1E00

struct Vector_1402E1EC0 : Grow_00000001402E1E00
{
    __forceinline void Erase(Element_1402E1B70* pFirst, Element_1402E1B70* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Element_1402E1B70));
            nSize = pFirst + nTail - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, pData + nSize);
        else if (nCount > nSize)
        {
            sub_00000001402E1E00(this, nCount);
            Element_1402E1B70* pTo = pData + nCount;
            for (Element_1402E1B70* p = pData + nSize; p != pTo; ++p)
                memset(p, 0, sizeof(*p));
            nSize = nCount;
        }
    }
};

struct Owner_1402E1EC0
{
    void* p00;
    Vector_1402E1EC0* pRecords;             // 0x08
};

// Sizes the record array for the count, clearing new records, and returns the first record.
// 0x00000001402E1EC0
Element_1402E1B70* sub_00000001402E1EC0(Owner_1402E1EC0* pThis, const unsigned long long* pCount)
{
    pThis->pRecords->Resize(*pCount);
    return pThis->pRecords->pData;
}
