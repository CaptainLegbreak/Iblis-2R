// Picks a sort pivot from a run of 120-byte entries keyed by their first unsigned: the median of the medians of
// three spread-out triples (Tukey's ninther), returned as a pointer into the run.
struct Entry_1408A4560
{
    unsigned int nKey;
    char pad04[0x74];
};

inline Entry_1408A4560* Median3_1408A4560(Entry_1408A4560* a, Entry_1408A4560* b, Entry_1408A4560* c)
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

// 0x00000001408A4560
Entry_1408A4560* sub_00000001408A4560(Entry_1408A4560* pFirst, Entry_1408A4560* pEnd)
{
    Entry_1408A4560* pMid = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    const long long nStep = (pEnd - pFirst + 1) / 8;
    Entry_1408A4560* pLast = pEnd;
    Entry_1408A4560* a = Median3_1408A4560(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_1408A4560* b = Median3_1408A4560(pMid - nStep, pMid, pMid + nStep);
    Entry_1408A4560* c = Median3_1408A4560(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1408A4560(a, b, c);
}
