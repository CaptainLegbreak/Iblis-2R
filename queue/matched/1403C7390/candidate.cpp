// Picks a sort pivot from a run of 16-byte entries keyed by their first unsigned: the median of the medians of
// three spread-out triples (Tukey's ninther), returned as a pointer into the run.
struct Entry_1403C7390
{
    unsigned int nKey;
    char pad04[0x0C];
};

inline Entry_1403C7390* Median3_1403C7390(Entry_1403C7390* a, Entry_1403C7390* b, Entry_1403C7390* c)
{
    if (a->nKey < b->nKey)
    {
        if (b->nKey < c->nKey)
            return b;
        if (a->nKey < c->nKey)
            return c;
        return a;
    }
    if (a->nKey < c->nKey)
        return a;
    if (b->nKey < c->nKey)
        return c;
    return b;
}

// 0x00000001403C7390
Entry_1403C7390* sub_00000001403C7390(Entry_1403C7390* pFirst, Entry_1403C7390* pEnd)
{
    Entry_1403C7390* pMid = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    const long long nStep = (pEnd - pFirst + 1) / 8;
    Entry_1403C7390* pLast = pEnd;
    Entry_1403C7390* a = Median3_1403C7390(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_1403C7390* b = Median3_1403C7390(pMid - nStep, pMid, pMid + nStep);
    Entry_1403C7390* c = Median3_1403C7390(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1403C7390(a, b, c);
}
