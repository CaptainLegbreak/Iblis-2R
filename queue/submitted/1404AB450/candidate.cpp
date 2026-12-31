// iblis: std:c++17
// A ring of up to 512 characters in 513 slots; the positions wrap round at the end.
struct Ring_1404AB450
{
    unsigned long long nHead;               // 0x000
    unsigned long long nTail;               // 0x008
    char aData[0x201];                      // 0x010

    struct Iterator
    {
        Ring_1404AB450* pRing;              // 0x00
        unsigned long long nPos;            // 0x08

        Iterator(Ring_1404AB450* p, unsigned long long n) : pRing(p), nPos(n) {}
        unsigned long long GetOffset() const
        {
            return (nPos < pRing->nHead ? nPos + 0x201 : nPos) - pRing->nHead;
        }
    };

    // How many characters stand from a up to b.
    static long long Distance(const Iterator& a, const Iterator& b)
    {
        const unsigned long long nFirst = a.GetOffset();
        return b.GetOffset() - nFirst;
    }
    Iterator Begin() { return Iterator(this, nHead); }
    Iterator End() { return Iterator(this, nTail); }
    void Reset()
    {
        nTail = 0;
        nHead = 0;
    }
    static unsigned long long PosOf(Iterator t) { return t.nPos; }
    // One slot on or back, wrapping round.
    static void Next(unsigned long long& n)
    {
        if (n++ == 0x200)
            n = 0;
    }
    static void Prev(unsigned long long& n)
    {
        if (n-- == 0)
            n = 0x200;
    }
    // Closes the gap from the front: what stands before it moves up.
    void CloseFront(unsigned long long nFirst, unsigned long long nLast)
    {
        if (nFirst == nLast)
            return;
        unsigned long long nFrom = nFirst;
        unsigned long long nTo = nLast;
        while (nFrom != nHead && nTo != nFirst)
        {
            Prev(nTo);
            Prev(nFrom);
            aData[nTo] = aData[nFrom];
        }
        for (const unsigned long long nBegin = nHead; nBegin != nFrom;)
        {
            Prev(nFrom);
            const char c = aData[nFrom];
            Prev(nTo);
            aData[nTo] = c;
        }
        nHead = nTo;
        if (nHead == nTail)
            Reset();
    }
    // Closes the gap from the back: what stands behind it moves down.
    void CloseBack(unsigned long long nFirst, unsigned long long nLast)
    {
        if (nFirst == nLast)
            return;
        unsigned long long nFrom = nLast;
        unsigned long long nTo = nFirst;
        while (nFrom != nTail && nTo != nLast)
        {
            aData[nTo] = aData[nFrom];
            Next(nFrom);
            Next(nTo);
        }
        for (const unsigned long long nEnd = nTail; nFrom != nEnd;)
        {
            aData[nTo] = aData[nFrom];
            Next(nTo);
            Next(nFrom);
        }
        nTail = nTo;
        if (nHead == nTail)
            Reset();
    }
    void Erase(const Iterator& tFirst, const Iterator& tLast);
};

// Takes the characters from tFirst up to tLast out, moving whichever side of them is shorter.
// 0x00000001404AB450
void Ring_1404AB450::Erase(const Iterator& tFirst, const Iterator& tLast)
{
    const long long nAfter = Distance(tLast, End());
    const long long nBefore = Distance(Begin(), tFirst);
    if (nBefore < nAfter)
        CloseFront(PosOf(tFirst), PosOf(tLast));
    else
        CloseBack(PosOf(tFirst), PosOf(tLast));
}
