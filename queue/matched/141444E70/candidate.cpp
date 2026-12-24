// Copies an int array into another: grows the target when it is too small (returning that call's error), copies the
// values, zeroes the target's leftover tail, then copies the count and the extra word. Copying onto itself does nothing.
struct IntArray_141444E70
{
    int nCount;         // 0x00
    int nCapacity;      // 0x04
    int nExtra;         // 0x08
    int* pData;         // 0x10
};

int sub_0000000141444510(IntArray_141444E70* pArray, int nCount);   // 0x0000000141444510

// 0x0000000141444E70
int sub_0000000141444E70(IntArray_141444E70* pFrom, IntArray_141444E70* pTo)
{
    if (pFrom != pTo)
    {
        if (pTo->nCapacity < pFrom->nCount)
        {
            int nError = sub_0000000141444510(pTo, pFrom->nCount);
            if (nError)
                return nError;
        }
        int* pSource = pFrom->pData;
        int* pTarget = pTo->pData;
        int i = 0;
        for (; i < pFrom->nCount; i++)
            *pTarget++ = *pSource++;
        for (; i < pTo->nCount; i++)
            *pTarget++ = 0;
        pTo->nCount = pFrom->nCount;
        pTo->nExtra = pFrom->nExtra;
    }
    return 0;
}
