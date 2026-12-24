#include <cstring>

#pragma pack(push, 4)
struct Record
{
    unsigned long long q00;                 // 0x00
    int n08;                                // 0x08
};
#pragma pack(pop)

struct Array;
void sub_0000000140221590(Array* self, unsigned long long required);   // 0x0000000140221590

struct Vector_140222600
{
    Record* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    __forceinline void Erase(Record* pFirst, Record* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Record));
            nSize = pFirst + nTail - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, pData + nSize);
        else if (nCount > nSize)
        {
            sub_0000000140221590((Array*)this, nCount);
            Record* pTo = pData + nCount;
            for (Record* p = pData + nSize; p != pTo; ++p)
                memset(p, 0, sizeof(*p));
            nSize = nCount;
        }
    }
};

struct Owner_140222600
{
    void* p00;
    Vector_140222600* pRecords;             // 0x08
};

// Sizes the record array for the count, clearing new records, and returns the first record.
// 0x0000000140222600
Record* sub_0000000140222600(Owner_140222600* pThis, const unsigned long long* pCount)
{
    pThis->pRecords->Resize(*pCount);
    return pThis->pRecords->pData;
}
