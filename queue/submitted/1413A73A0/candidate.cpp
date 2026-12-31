#include <string.h>

typedef int (*Compare)(void* pContext, const void* pLeft, const void* pRight);

static const int kMinQuickSort = 9;

void sub_00000001413A71F0(char* pBase, int nCount, int nSize, Compare pfnCompare, void* pContext, void* pTemp);   // 0x00000001413A71F0

// Sorts the items nStart to nLimit - 1 of an array by quicksort, and by insertion once fewer than nine are left.
// pMiddle and pSwap each hold one item.
// 0x00000001413A73A0
void sub_00000001413A73A0(char* pArray, int nStart, int nLimit, int nSize, Compare pfnCompare, void* pContext, void* pMiddle, void* pSwap)
{
    int nLeft, nRight;

    do
    {
        if ((nStart + kMinQuickSort) >= nLimit)
        {
            sub_00000001413A71F0(pArray + nStart * nSize, nLimit - nStart, nSize, pfnCompare, pContext, pMiddle);
            break;
        }

        nLeft = nStart;
        nRight = nLimit;
        memcpy(pMiddle, pArray + (size_t)((nStart + nLimit) / 2) * nSize, nSize);

        do
        {
            while (pfnCompare(pContext, pArray + nLeft * nSize, pMiddle) < 0)
                ++nLeft;
            while (pfnCompare(pContext, pMiddle, pArray + (nRight - 1) * nSize) < 0)
                --nRight;

            if (nLeft < nRight)
            {
                --nRight;
                if (nLeft < nRight)
                {
                    memcpy(pSwap, pArray + (size_t)nLeft * nSize, nSize);
                    memcpy(pArray + (size_t)nLeft * nSize, pArray + (size_t)nRight * nSize, nSize);
                    memcpy(pArray + (size_t)nRight * nSize, pSwap, nSize);
                }
                ++nLeft;
            }
        } while (nLeft < nRight);

        // The shorter part is sorted by a call, the longer one by going round again.
        if ((nRight - nStart) < (nLimit - nLeft))
        {
            if (nStart < (nRight - 1))
                sub_00000001413A73A0(pArray, nStart, nRight, nSize, pfnCompare, pContext, pMiddle, pSwap);
            nStart = nLeft;
        }
        else
        {
            if (nLeft < (nLimit - 1))
                sub_00000001413A73A0(pArray, nLeft, nLimit, nSize, pfnCompare, pContext, pMiddle, pSwap);
            nLimit = nRight;
        }
    } while (nStart < (nLimit - 1));
}
