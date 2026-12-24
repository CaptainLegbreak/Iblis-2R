struct Entry_14012A080
{
    int nValue;                             // 0x00
    long long nData;                        // 0x08

    Entry_14012A080() : nValue(0), nData(0) {}
    Entry_14012A080(const Entry_14012A080& tOther) : nValue(tOther.nValue), nData(tOther.nData) {}
    Entry_14012A080& operator=(const Entry_14012A080& tOther)
    {
        nValue = tOther.nValue;
        nData = tOther.nData;
        return *this;
    }
};

struct Ring_14012A080;

struct Iterator_14012A080
{
    Ring_14012A080* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08
};

// A ring of 0x401 entries; nHead is the first used slot and nTail one past the last.
struct Ring_14012A080
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Entry_14012A080 aEntries[0x401];        // 0x10

    static unsigned long long Next(unsigned long long nIndex) { return nIndex == 0x400 ? 0 : nIndex + 1; }
    void sub_000000014012A080(Iterator_14012A080 tFirst, Iterator_14012A080 tLast);
};

// Erases [tFirst, tLast): moves the entries after the range down over it and pulls the tail back, emptying the ring
// when nothing is left.
// 0x000000014012A080
void Ring_14012A080::sub_000000014012A080(Iterator_14012A080 tFirst, Iterator_14012A080 tLast)
{
    unsigned long long nTo = tFirst.nIndex;
    if (nTo == tLast.nIndex)
        return;
    unsigned long long nFrom = tLast.nIndex;
    while (nFrom != nTail)
    {
        if (nTo == tLast.nIndex)
            break;
        aEntries[nTo] = Entry_14012A080();
        aEntries[nTo] = aEntries[nFrom];
        nFrom = Next(nFrom);
        nTo = Next(nTo);
    }
    unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        aEntries[nTo] = aEntries[nFrom];
        nTo = Next(nTo);
        nFrom = Next(nFrom);
    }
    nTail = nTo;
    if (nHead == nTo)
    {
        nTail = 0;
        nHead = 0;
    }
}
