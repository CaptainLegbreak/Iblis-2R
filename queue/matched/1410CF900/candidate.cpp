inline void Reverse_1410CF900(unsigned int* pIndices, unsigned int nFirst, unsigned int nLast)
{
    unsigned int nMiddle = (nFirst + nLast) >> 1;
    for (unsigned int j = nFirst; j <= nMiddle; j++)
    {
        unsigned int* pA = &pIndices[j];
        unsigned int* pB = &pIndices[nFirst - j + nLast];
        unsigned long long nTemp = *pA;
        *pA = *pB;
        *pB = nTemp;
    }
}

// Joins strip segments: each segment that ends in a repeated pair is reversed in place and stitched to the previous
// one; the last segment is reversed at the end.
// 0x00000001410CF900
void sub_00000001410CF900(unsigned int* pIndices, unsigned int nCount)
{
    if (!nCount)
        return;
    unsigned int i = 0;
    unsigned int nStart = 0;
    do
    {
        if (i == nCount - 1)
        {
            Reverse_1410CF900(pIndices, nStart, i);
            if (nStart)
                pIndices[nStart - 1] = pIndices[nStart];
            i += 1;
        }
        else if (pIndices[i] == pIndices[i + 1] && pIndices[i + 2] == pIndices[i + 3])
        {
            Reverse_1410CF900(pIndices, nStart, i);
            pIndices[i + 1] = pIndices[i];
            i += 3;
            if (nStart)
                pIndices[nStart - 1] = pIndices[nStart];
            nStart = i;
        }
        else
            i += 1;
    } while (i < nCount);
}
