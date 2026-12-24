// An 8-byte entry sorted by the unsigned key at its start.
struct Entry_140E97BD0
{
    unsigned int nKey;      // 0x00
    unsigned int n04;       // 0x04
};

// A pointer slot of the sort's explicit stack; its constructor clears it.
struct Slot_140E97BD0
{
    Entry_140E97BD0* p;

    Slot_140E97BD0();   // 0x0000000140772850
};
// iblis: differs the shared constructor that zeroes one 8-byte value

inline void Swap_140E97BD0(Entry_140E97BD0* a, Entry_140E97BD0* b)
{
    Entry_140E97BD0 t = *a;
    *a = *b;
    *b = t;
}

// Sorts [pBegin, pEnd) by key, ascending: a quicksort that keeps its pending ranges on a 28-deep stack and finishes
// ranges of up to 12 entries with a selection sort.
// 0x0000000140E97BD0
void sub_0000000140E97BD0(Entry_140E97BD0* pBegin, Entry_140E97BD0* pEnd)
{
    if ((int)(pEnd - pBegin) < 2)
        return;
    Slot_140E97BD0 aLow[28];
    Slot_140E97BD0 aHigh[28];
    int nStack = 0;
    Entry_140E97BD0* lo = pBegin;
    Entry_140E97BD0* hi = pEnd - 1;
    for (;;)
    {
        unsigned int nSize = (unsigned int)(hi + 1 - lo);
        if (nSize <= 12)
        {
            while (hi > lo)
            {
                Entry_140E97BD0* pMax = hi;
                for (Entry_140E97BD0* p = hi; p > lo;)
                {
                    --p;
                    if (!(p->nKey < pMax->nKey))
                        pMax = p;
                }
                if (pMax != hi)
                    Swap_140E97BD0(pMax, hi);
                --hi;
            }
        }
        else
        {
            Entry_140E97BD0* mid = lo + nSize / 2;
            if (mid->nKey < lo->nKey)
                Swap_140E97BD0(lo, mid);
            if (hi->nKey < lo->nKey)
                Swap_140E97BD0(lo, hi);
            if (hi->nKey < mid->nKey)
                Swap_140E97BD0(mid, hi);

            Entry_140E97BD0* loguy = lo;
            Entry_140E97BD0* higuy = hi;
            for (;;)
            {
                if (mid > loguy)
                {
                    do
                        ++loguy;
                    while (loguy < mid && loguy->nKey <= mid->nKey);
                }
                if (mid <= loguy)
                {
                    do
                        ++loguy;
                    while (loguy <= hi && loguy->nKey <= mid->nKey);
                }
                do
                    --higuy;
                while (higuy > mid && mid->nKey < higuy->nKey);
                if (higuy < loguy)
                    break;
                Swap_140E97BD0(loguy, higuy);
                if (mid == higuy)
                    mid = loguy;
            }

            ++higuy;
            if (mid < higuy)
            {
                do
                    --higuy;
                while (higuy > mid && mid->nKey == higuy->nKey);
            }
            if (mid >= higuy)
            {
                do
                    --higuy;
                while (higuy > lo && mid->nKey == higuy->nKey);
            }

            if ((int)(hi - loguy) <= (int)(higuy - lo))
            {
                if (lo < higuy)
                {
                    aLow[nStack].p = lo;
                    aHigh[nStack].p = higuy;
                    ++nStack;
                }
                if (loguy < hi)
                {
                    lo = loguy;
                    continue;
                }
            }
            else
            {
                if (loguy < hi)
                {
                    aLow[nStack].p = loguy;
                    aHigh[nStack].p = hi;
                    ++nStack;
                }
                if (lo < higuy)
                {
                    hi = higuy;
                    continue;
                }
            }
        }
        --nStack;
        if (nStack < 0)
            return;
        lo = aLow[nStack].p;
        hi = aHigh[nStack].p;
    }
}
