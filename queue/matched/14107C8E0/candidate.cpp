#include <string.h>

struct List_14107C8E0 { char a[0x10]; };
struct StridedArray_141017250 { char a[0x10]; };

// An array of fixed-size records: data, count and stride, each record starting with a pointer.
struct Records_14107C8E0
{
    char* pData;                        // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nStride;               // 0x0C
};

void sub_000000014107C9A0(List_14107C8E0* pList);   // 0x000000014107C9A0
void sub_0000000141017250(StridedArray_141017250* pArray);   // 0x0000000141017250

struct Cache_14107C8E0
{
    char pad00[0x08];
    List_14107C8E0 tFirst;              // 0x08
    List_14107C8E0 tSecond;             // 0x18
    StridedArray_141017250 tThird;             // 0x28
    Records_14107C8E0 tRecords;         // 0x38
    StridedArray_141017250 tFifth;             // 0x48
    List_14107C8E0 tSixth;              // 0x58
};

// Clears the parts the mask names: bit 0 to bit 5 for the six parts in order; the records only lose their pointers.
// 0x000000014107C8E0
void sub_000000014107C8E0(Cache_14107C8E0* pThis, unsigned int nMask)
{
    if (nMask & 1)
        sub_000000014107C9A0(&pThis->tFirst);
    if (nMask & 2)
        sub_000000014107C9A0(&pThis->tSecond);
    if (nMask & 4)
        sub_0000000141017250(&pThis->tThird);
    if (nMask & 8)
    {
        Records_14107C8E0* pRecords = &pThis->tRecords;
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
        sub_0000000141017250(&pThis->tFifth);
    if (nMask & 0x20)
        sub_000000014107C9A0(&pThis->tSixth);
}
