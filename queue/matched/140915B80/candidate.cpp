// Picks a sort pivot from a run of 120-byte entries keyed by their first unsigned: the median of the medians of
// three spread-out triples (Tukey's ninther), returned as a pointer into the run.
struct Entry_140915B80
{
    unsigned int nKey;
    char pad04[0x74];
};

inline Entry_140915B80* Median3_140915B80(Entry_140915B80* a, Entry_140915B80* b, Entry_140915B80* c)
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

// 0x0000000140915B80
Entry_140915B80* sub_0000000140915B80(Entry_140915B80* pFirst, Entry_140915B80* pEnd)
{
    Entry_140915B80* pMid = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    const long long nStep = (pEnd - pFirst + 1) / 8;
    Entry_140915B80* pLast = pEnd;
    Entry_140915B80* a = Median3_140915B80(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_140915B80* b = Median3_140915B80(pMid - nStep, pMid, pMid + nStep);
    Entry_140915B80* c = Median3_140915B80(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140915B80(a, b, c);
}
