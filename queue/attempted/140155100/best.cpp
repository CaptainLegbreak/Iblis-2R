struct Entry_140155100
{
    int nValue;                             // 0x00
    long long nData;                        // 0x08

    Entry_140155100() : nValue(0), nData(0) {}
    Entry_140155100(const Entry_140155100& tOther) : nValue(tOther.nValue), nData(tOther.nData) {}
    Entry_140155100& operator=(const Entry_140155100& tOther)
    {
        nValue = tOther.nValue;
        nData = tOther.nData;
        return *this;
    }
};

struct Ring_140155100;

struct Iterator_140155100
{
    Ring_140155100* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08
};

// A ring of 0x401 entries; nHead is the first used slot and nTail one past the last.
struct Ring_140155100
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Entry_140155100 aEntries[0x401];        // 0x10

    static unsigned long long Next(unsigned long long nIndex) { return nIndex == 0x400 ? 0 : nIndex + 1; }
    void sub_0000000140155100(Iterator_140155100 tFirst, Iterator_140155100 tLast);
};

// Erases [tFirst, tLast): moves the entries after the range down over it and pulls the tail back, emptying the ring
// when nothing is left.
// 0x0000000140155100
void Ring_140155100::sub_0000000140155100(Iterator_140155100 tFirst, Iterator_140155100 tLast)
{
    unsigned long long nTo = tFirst.nIndex;
    if (nTo == tLast.nIndex)
        return;
    unsigned long long nFrom = tLast.nIndex;
    while (nFrom != nTail)
    {
        if (nTo == tLast.nIndex)
            break;
        aEntries[nTo] = Entry_140155100();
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
