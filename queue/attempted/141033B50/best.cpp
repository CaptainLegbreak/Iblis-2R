// An entry sorted by its float key.
struct Entry_141033B50
{
    float fKey;                             // 0x00
    unsigned int nValue;                    // 0x04
};

// Sorts [pBegin, pEnd) by key, ascending: each pass moves the largest remaining entry to the end (selection sort).
// 0x0000000141033B50
void sub_0000000141033B50(Entry_141033B50* pBegin, Entry_141033B50* pEnd)
{
    for (Entry_141033B50* pLast = pEnd - 1; pLast > pBegin; --pLast)
    {
        Entry_141033B50* pMax = pLast;
        float fMax = pLast->fKey;
        for (Entry_141033B50* p = pLast; p > pBegin;)
        {
            --p;
            if (p->fKey >= fMax)
            {
                fMax = p->fKey;
                pMax = p;
            }
        }
        if (pMax != pLast)
        {
            Entry_141033B50 tTemp = *pMax;
            *pMax = *pLast;
            *pLast = tTemp;
        }
    }
}
