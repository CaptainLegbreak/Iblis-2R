// Introsort over 16-byte entries keyed by their first unsigned int.

struct Entry_14041F480
{
    unsigned int nKey;
    unsigned int pad[3];
};

// A one-byte comparator object: the sort only orders the unsigned key.
struct Less_14041F480
{
    bool bFlag;
    bool operator()(const Entry_14041F480& a, const Entry_14041F480& b) const { return a.nKey < b.nKey; }
};

void* sub_000000014041F960(void* pFirst, void* pEnd, Less_14041F480 tLess);   // 0x000000014041F960
void sub_000000014041F480(Entry_14041F480* pFirst, Entry_14041F480* pLast, long long nIdeal, Less_14041F480 tLess);
void sub_000000014041FAB0(void* pFirst, void* pLast, Less_14041F480 tLess);   // 0x000000014041F960

static __forceinline void Swap_14041F480(Entry_14041F480* pA, Entry_14041F480* pB)
{
    Entry_14041F480 t = *pA;
    *pA = *pB;
    *pB = t;
}

// 0x000000014041F480
void sub_000000014041F480(Entry_14041F480* pFirst, Entry_14041F480* pLast, long long nIdeal, Less_14041F480 tLess)
{
    Entry_14041F480* pEnd = pLast;
    if ((((char*)pLast - (char*)pFirst) & ~0xFLL) > 0x200)
    {
        for (;;)
        {
            if ((((char*)pEnd - (char*)pFirst) & ~0xFLL) <= 0x200)
                break;
            if (nIdeal <= 0)
                break;

            Entry_14041F480* pPrev = pEnd - 1;
            Entry_14041F480* pPivot = (Entry_14041F480*)sub_000000014041F960(pFirst, pEnd, tLess);
            Swap_14041F480(pPrev, pPivot);

            Entry_14041F480* pLo = pFirst;
            Entry_14041F480* pHi = pPrev;
            Entry_14041F480* pEqLo = pFirst;
            Entry_14041F480* pEqHi = pPrev;

            for (;;)
            {
                while (tLess(*pLo, *pPrev))
                    ++pLo;
                do
                {
                    --pHi;
                } while (tLess(*pPrev, *pHi) && pHi != pFirst);
                if (pLo >= pHi)
                    break;
                Swap_14041F480(pLo, pHi);
                if (!tLess(*pLo, *pPrev) && !tLess(*pPrev, *pLo))
                {
                    Swap_14041F480(pLo, pEqLo);
                    ++pEqLo;
                }
                if (!tLess(*pPrev, *pHi) && !tLess(*pHi, *pPrev))
                {
                    Swap_14041F480(pEqHi - 1, pHi);
                    --pEqHi;
                }
                ++pLo;
            }

            Swap_14041F480(pLo, pPrev);
            ++pLo;

            Entry_14041F480* pA = pFirst;
            Entry_14041F480* pB = pLo - 2;
            Entry_14041F480* pC = pFirst + 1;
            while (pC < pEqLo)
            {
                Swap_14041F480(pA, pB);
                pA = pC;
                ++pC;
                --pB;
            }

            Entry_14041F480* pIt = pPrev - 1;
            while (pIt > pEqHi)
            {
                Swap_14041F480(pIt, pLo);
                ++pLo;
                --pIt;
            }

            nIdeal >>= 1;
            sub_000000014041F480(pFirst, pB + 1, nIdeal, tLess);
            pFirst = pLo;
        }
    }

    if ((((char*)pEnd - (char*)pFirst) & ~0xFLL) > 0x200)
    {
        sub_000000014041FAB0(pFirst, pEnd, tLess);
        return;
    }

    if (pEnd <= pFirst)
        return;
    Entry_14041F480* pCur = pFirst + 1;
    if (pCur == pEnd)
        return;
    for (;;)
    {
        Entry_14041F480 t = *pCur;
        Entry_14041F480* p = pCur;
        while (p != pFirst && tLess(t, p[-1]))
        {
            *p = p[-1];
            --p;
        }
        *p = t;
        ++pCur;
        if (pCur == pEnd)
            return;
    }
}
