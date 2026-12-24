struct Words_1414490B0
{
    int nUsed;                              // 0x00
    int nCapacity;                          // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int* pWords;                            // 0x10
};

// Drops the first nCount words: the rest move down and the freed top words become zero. Dropping all of them (or
// more) clears the whole buffer.
// 0x00000001414490B0
void sub_00000001414490B0(Words_1414490B0* pThis, int nCount)
{
    if (nCount <= 0)
        return;
    int* pWords = pThis->pWords;
    if (pThis->nUsed <= nCount)
    {
        pThis->n08 = 0;
        pThis->nUsed = 0;
        for (int i = 0; i < pThis->nCapacity; ++i)
            pWords[i] = 0;
        return;
    }
    int* pSource = pWords + nCount;
    int i = 0;
    for (; i < pThis->nUsed - nCount; ++i)
        *pWords++ = *pSource++;
    for (; i < pThis->nUsed; ++i)
        *pWords++ = 0;
    pThis->nUsed -= nCount;
}
