#include <string.h>

struct List_140FF8610 { char a[0x10]; };
struct StridedArray_140F92F80 { char a[0x10]; };

// An array of fixed-size records: data, count and stride, each record starting with a pointer.
struct Records_140FF8610
{
    char* pData;                        // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nStride;               // 0x0C
};

void sub_0000000140FF86D0(List_140FF8610* pList);   // 0x0000000140FF86D0
void sub_0000000140F92F80(StridedArray_140F92F80* pArray);   // 0x0000000140F92F80

struct Cache_140FF8610
{
    char pad00[0x08];
    List_140FF8610 tFirst;              // 0x08
    List_140FF8610 tSecond;             // 0x18
    StridedArray_140F92F80 tThird;             // 0x28
    Records_140FF8610 tRecords;         // 0x38
    StridedArray_140F92F80 tFifth;             // 0x48
    List_140FF8610 tSixth;              // 0x58
};

// Clears the parts the mask names: bit 0 to bit 5 for the six parts in order; the records only lose their pointers.
// 0x0000000140FF8610
void sub_0000000140FF8610(Cache_140FF8610* pThis, unsigned int nMask)
{
    if (nMask & 1)
        sub_0000000140FF86D0(&pThis->tFirst);
    if (nMask & 2)
        sub_0000000140FF86D0(&pThis->tSecond);
    if (nMask & 4)
        sub_0000000140F92F80(&pThis->tThird);
    if (nMask & 8)
    {
        Records_140FF8610* pRecords = &pThis->tRecords;
        if (pRecords->pData && pRecords->nCount)
        {
            if (pRecords->nStride != 8)
            {
                for (unsigned int i = 0; i < pRecords->nCount; ++i)
                    *(void**)(pRecords->pData + i * pRecords->nStride) = nullptr;
            }
            else
                memset(pRecords->pData, 0, pRecords->nCount * 8);
        }
    }
    if (nMask & 0x10)
        sub_0000000140F92F80(&pThis->tFifth);
    if (nMask & 0x20)
        sub_0000000140FF86D0(&pThis->tSixth);
}
