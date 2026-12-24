// Ported from D2R 93847 0x00000001405D2040 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x0000000140472520
// A heap build over an array of record pointers (the make-heap step of a sort), used by the pet AI among others:
// each hole from (count - 2) / 2 down to 0 is sifted down and its value pushed back up. Records order by the int at
// +0x04 (lower first), then the int at +0x00 (higher first), then by address; the heap keeps the records that do
// not order first at the top.

struct D2SortedRecordStrc
{
    int nSecondary;
    int nPrimary;
};

static __forceinline bool RecordLess(const D2SortedRecordStrc* pLeft, const D2SortedRecordStrc* pRight)
{
    if (pLeft->nPrimary < pRight->nPrimary)
        return true;
    if (pLeft->nPrimary > pRight->nPrimary)
        return false;
    if (pLeft->nSecondary > pRight->nSecondary)
        return true;
    if (pLeft->nSecondary < pRight->nSecondary)
        return false;
    return pLeft < pRight;
}

static __forceinline bool HeapCompare(const D2SortedRecordStrc* pLeft, const D2SortedRecordStrc* pRight)
{
    return !RecordLess(pLeft, pRight);
}

// 0x0000000140472520
void sub_0000000140472520_MakeHeap(D2SortedRecordStrc** ppFirst, D2SortedRecordStrc** ppLast)
{
    const long long nBottom = ppLast - ppFirst;
    if (nBottom < 2)
        return;

    for (long long nStart = (nBottom - 2) / 2; ; --nStart)
    {
        D2SortedRecordStrc* pValue = ppFirst[nStart];
        const long long nTop = nStart;
        long long nHole = nStart;
        long long nIndex = 2 * nHole + 2;
        for (; nIndex < nBottom; nIndex = 2 * nIndex + 2)
        {
            if (HeapCompare(ppFirst[nIndex], ppFirst[nIndex - 1]))
                --nIndex;
            ppFirst[nHole] = ppFirst[nIndex];
            nHole = nIndex;
        }

        if (nIndex == nBottom)
        {
            ppFirst[nHole] = ppFirst[nIndex - 1];
            nHole = nIndex - 1;
        }

        for (nIndex = (nHole - 1) / 2; nHole > nTop && HeapCompare(ppFirst[nIndex], pValue); nIndex = (nIndex - 1) / 2)
        {
            ppFirst[nHole] = ppFirst[nIndex];
            nHole = nIndex;
        }
        ppFirst[nHole] = pValue;

        if (nStart == 0)
            break;
    }
}
