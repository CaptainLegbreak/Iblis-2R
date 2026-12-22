// Halves the counts of an adaptive arithmetic coder's model. Values seen once or less leave the model, the last one taking
// their place; the most frequent value then moves to the end. The escape (entry 0) stays while values are missing.
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
struct Model_140E35B40
{
    unsigned short nTotal;                  // 0x00
    unsigned short n02;                     // 0x02
    unsigned short n04;                     // 0x04
    unsigned short n06;                     // 0x06
    unsigned short n08;                     // 0x08
    unsigned short nUsed;                   // 0x0A
    unsigned short n0C;                     // 0x0C
    unsigned short nMaximum;                // 0x0E
    unsigned short* pValues;                // 0x10
    unsigned short* pCounts;                // 0x18
};

// 0x0000000140E35B40
void sub_0000000140E35B40(Model_140E35B40* pModel, long long nMostCount_, long long u2_, long long u3_)
{
    unsigned int nMost = 0xFFFFFFFF;
    unsigned int& nMostCount = *(unsigned int*)&nMostCount_;
    nMostCount = 0;

    pModel->pCounts[0] >>= 1;
    pModel->nTotal = pModel->pCounts[0];

    for (unsigned int i = 1; i <= pModel->nUsed; ++i)
    {
        unsigned long long& k = *(unsigned long long*)&u3_; k = i;
        while (pModel->pCounts[k] <= 1)
        {
            if (i < pModel->nUsed)
            {
                pModel->pCounts[k] = pModel->pCounts[pModel->nUsed];
                pModel->pCounts[pModel->nUsed] = 0;
                pModel->pValues[k] = pModel->pValues[pModel->nUsed];
                --pModel->nUsed;
            }
            else
            {
                pModel->pCounts[k] = 0;
                --pModel->nUsed;
                goto Done;
            }
        }
        pModel->pCounts[k] >>= 1;
        pModel->nTotal += pModel->pCounts[k];
        if (pModel->pCounts[k] > nMostCount)
        {
            nMost = i;
            nMostCount = pModel->pCounts[k];
        }
    }
Done:
    if (nMostCount && pModel->nUsed && nMost != pModel->nUsed)
    {
        const unsigned int nLast = pModel->nUsed;
        unsigned short n = pModel->pCounts[nLast];
        pModel->pCounts[nLast] = pModel->pCounts[nMost];
        pModel->pCounts[nMost] = n;
        n = pModel->pValues[nLast];
        AtK(pModel->pValues, nLast) = pModel->pValues[nMost];
        pModel->pValues[nMost] = n;
    }
    if (pModel->nUsed != pModel->nMaximum && pModel->pCounts[0] == 0)
    {
        pModel->pCounts[0] = 1;
        ++pModel->nTotal;
    }
}
