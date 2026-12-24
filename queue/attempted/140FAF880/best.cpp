// An entry sorted by its float key.
struct Entry_140FAF880
{
    float fKey;                             // 0x00
    unsigned int nValue;                    // 0x04
};

// Sorts [pBegin, pEnd) by key, ascending: each pass moves the largest remaining entry to the end (selection sort).
// 0x0000000140FAF880
void sub_0000000140FAF880(Entry_140FAF880* pBegin, Entry_140FAF880* pEnd)
{
    for (Entry_140FAF880* pLast = pEnd - 1; pLast > pBegin; --pLast)
    {
        Entry_140FAF880* pMax = pLast;
        float fMax = pLast->fKey;
        for (Entry_140FAF880* p = pLast; p > pBegin;)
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
            Entry_140FAF880 tTemp = *pMax;
            *pMax = *pLast;
            *pLast = tTemp;
        }
    }
}
