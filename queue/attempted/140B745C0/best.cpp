// Introsort over 16-byte entries keyed by their first unsigned int.

struct Entry_140B745C0
{
    unsigned long long nKey;
    int nDelta;
    int nPad;

};

// A one-byte comparator object: the sort only orders the unsigned key.
struct Less_140B745C0
{
    bool bFlag;
    bool operator()(const Entry_140B745C0& a, const Entry_140B745C0& b) const { return a.nKey < b.nKey; }
};

void* sub_0000000140B74800(void* pFirst, void* pEnd, Less_140B745C0 tLess);   // 0x0000000140B74800
void sub_0000000140B745C0(Entry_140B745C0* pFirst, Entry_140B745C0* pLast, long long nIdeal, Less_140B745C0 tLess);
void sub_0000000140B74950(void* pFirst, void* pLast, Less_140B745C0 tLess);   // 0x0000000140B74800

static __forceinline void Swap_140B745C0(Entry_140B745C0* pA, Entry_140B745C0* pB)
{
    Entry_140B745C0 t = *pA;
    *pA = *pB;
    *pB = t;
}

// 0x0000000140B745C0
void sub_0000000140B745C0(Entry_140B745C0* pFirst, Entry_140B745C0* pLast, long long nIdeal, Less_140B745C0 tLess)
{
    Entry_140B745C0* pEnd = pLast;
    if ((((char*)pLast - (char*)pFirst) & ~0xFLL) > 0x200)
    {
        for (;;)
        {
            if (nIdeal <= 0)
                break;

            Entry_140B745C0* pPrev = pEnd - 1;
            Entry_140B745C0* pPivot = (Entry_140B745C0*)sub_0000000140B74800(pFirst, pEnd, tLess);
            Swap_140B745C0(pPrev, pPivot);

            Entry_140B745C0* pLo = pFirst;
            Entry_140B745C0* pHi = pPrev;
            Entry_140B745C0* pEqLo = pFirst;
            Entry_140B745C0* pEqHi = pPrev;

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
                Swap_140B745C0(pLo, pHi);
                if (!tLess(*pLo, *pPrev) && !tLess(*pPrev, *pLo))
                {
                    Swap_140B745C0(pLo, pEqLo);
                    ++pEqLo;
                }
                if (!tLess(*pPrev, *pHi) && !tLess(*pHi, *pPrev))
                {
                    Swap_140B745C0(pEqHi - 1, pHi);
                    --pEqHi;
                }
                ++pLo;
            }

            Swap_140B745C0(pLo, pPrev);
            ++pLo;

            Entry_140B745C0* pA = pFirst;
            Entry_140B745C0* pB = pLo - 2;
            Entry_140B745C0* pC = pFirst + 1;
            while (pC < pEqLo)
            {
                Swap_140B745C0(pA, pB);
                pA = pC;
                ++pC;
                --pB;
            }

            Entry_140B745C0* pIt = pPrev - 1;
            while (pIt > pEqHi)
            {
                Swap_140B745C0(pIt, pLo);
                ++pLo;
                --pIt;
            }

            nIdeal >>= 1;
            sub_0000000140B745C0(pFirst, pB + 1, nIdeal, tLess);
            pFirst = pLo;
            if ((((char*)pEnd - (char*)pFirst) & ~0xFLL) <= 0x200)
                break;
        }
    }

    if ((((char*)pEnd - (char*)pFirst) & ~0xFLL) > 0x200)
    {
        sub_0000000140B74950(pFirst, pEnd, tLess);
        return;
    }

    if (pEnd <= pFirst)
        return;
    Entry_140B745C0* pCur = pFirst + 1;
    if (pCur == pEnd)
        return;
    for (;;)
    {
        Entry_140B745C0 t = *pCur;
        Entry_140B745C0* p = pCur;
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
