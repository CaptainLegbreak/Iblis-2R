// Picks a sort pivot from a run of 20-byte entries keyed by their first unsigned: the median of the medians of
// three spread-out triples (Tukey's ninther), returned as a pointer into the run.
struct Entry_14041FCD0
{
    unsigned int nKey;
    char pad04[0x10];
};

inline Entry_14041FCD0* Median3_14041FCD0(Entry_14041FCD0* a, Entry_14041FCD0* b, Entry_14041FCD0* c)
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

// 0x000000014041FCD0
Entry_14041FCD0* sub_000000014041FCD0(Entry_14041FCD0* pFirst, Entry_14041FCD0* pEnd)
{
    Entry_14041FCD0* pMid = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    const long long nStep = (pEnd - pFirst + 1) / 8;
    Entry_14041FCD0* pLast = pEnd;
    Entry_14041FCD0* a = Median3_14041FCD0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_14041FCD0* b = Median3_14041FCD0(pMid - nStep, pMid, pMid + nStep);
    Entry_14041FCD0* c = Median3_14041FCD0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_14041FCD0(a, b, c);
}
