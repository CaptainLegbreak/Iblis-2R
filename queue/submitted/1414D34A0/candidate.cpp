// Copies an int array into another: grows the target when it is too small (returning that call's error), copies the
// values, zeroes the target's leftover tail, then copies the count and the extra word. Copying onto itself does nothing.
struct IntArray_1414D34A0
{
    int nCount;         // 0x00
    int nCapacity;      // 0x04
    int nExtra;         // 0x08
    int* pData;         // 0x10
};

int sub_00000001414D2B40(IntArray_1414D34A0* pArray, int nCount);   // 0x00000001414D2B40

// 0x00000001414D34A0
int sub_00000001414D34A0(IntArray_1414D34A0* pFrom, IntArray_1414D34A0* pTo)
{
    if (pFrom != pTo)
    {
        if (pTo->nCapacity < pFrom->nCount)
        {
            int nError = sub_00000001414D2B40(pTo, pFrom->nCount);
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
