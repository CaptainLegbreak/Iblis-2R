// iblis: std:c++17
// adjust_heap for 0x258-byte elements: moves the hole down to the bottom along the
// larger children, then pushes the value back up from there.
struct Record_1407B9060
{
    char aData[0x258];
    Record_1407B9060* Assign(Record_1407B9060* pOther);   // 0x00000001407B9060
};

struct Less_1407B9510
{
    char nUnused;
};

bool IsLess(const Less_1407B9510* pLess, const Record_1407B9060& tLeft, const Record_1407B9060& tRight);   // 0x00000001407B8C10

// 0x00000001407B9510
void sub_00000001407B9510(Record_1407B9060* pFirst, long long nHole, long long nBottom, Record_1407B9060&& tValue, Less_1407B9510 tPred)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nHole + 2)
    {
        bool bIsLess = IsLess(nullptr, pFirst[nIdx], pFirst[nIdx - 1]);
        bool& bLess = bIsLess;
        long long nChild = nIdx - 1;
        if (!bLess)
            nChild = nIdx;
        pFirst[nHole].Assign(&pFirst[nChild]);
        nHole = nChild;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole].Assign(&pFirst[nIdx - 1]);
        nHole = nIdx - 1;
    }
    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && IsLess(nullptr, pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole].Assign(&pFirst[nParent]);
        nHole = nParent;
    }
    pFirst[nHole].Assign(&tValue);
}
