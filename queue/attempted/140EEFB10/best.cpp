struct Entry_140EEFB10
{
    unsigned long long nKey;
    unsigned long long nValue;
};

struct Job_140EEFB10
{
    char pad00[0x70];
    unsigned int nPass;         // 0x70
    unsigned int nStart;        // 0x74
    char pad78[4];
    unsigned int nLeft;         // 0x7C
    unsigned int nRight;        // 0x80
};

struct Sorter_140EEFB10
{
    char pad00[0x98];
    char abBuffers[0x18];       // 0x98: two buffer pointers, 8-aligned inside

    void sub_0000000140EEFB10(const Job_140EEFB10* pJob);
};

// One merge step of a ping-pong merge sort: merges two neighbouring sorted runs of the pass's source buffer
// into the other buffer, by key.
// 0x0000000140EEFB10
void Sorter_140EEFB10::sub_0000000140EEFB10(const Job_140EEFB10* pJob)
{
    Entry_140EEFB10** ppBuffers = (Entry_140EEFB10**)((unsigned long long)abBuffers & ~7ull);
    Entry_140EEFB10* pSource = ppBuffers[pJob->nPass & 1];
    Entry_140EEFB10* pDest = ppBuffers[(pJob->nPass - 1) & 1] + pJob->nStart;
    Entry_140EEFB10* pFirst1 = pSource + pJob->nStart;
    Entry_140EEFB10* pLast1 = pFirst1 + pJob->nLeft;
    Entry_140EEFB10* pFirst2 = pSource + (pJob->nStart + pJob->nLeft);
    Entry_140EEFB10* pLast2 = pFirst2 + pJob->nRight;
    while (pFirst1 < pLast1 && pFirst2 < pLast2)
    {
        bool bFirst = pFirst1->nKey < pFirst2->nKey;
        *pDest = bFirst ? *pFirst1 : *pFirst2;
        if (bFirst)
            ++pFirst1;
        else
            ++pFirst2;
        ++pDest;
    }
    while (pFirst1 < pLast1)
        *pDest++ = *pFirst1++;
    while (pFirst2 < pLast2)
        *pDest++ = *pFirst2++;
}
