// Erases [first, last) from a 512-byte ring buffer (0x201 slots), shifting whichever side of the range is shorter;
// the ring becomes empty (head = tail = 0) when the shift meets the other end. Returns the iterator after the range.

struct Ring_1404AA540;

struct RingIt_1404AA540
{
    Ring_1404AA540* pRing;
    unsigned long long nIndex;
};

struct Ring_1404AA540
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    unsigned char aData[0x201];             // 0x10

    RingIt_1404AA540 sub_00000001404AA540(const RingIt_1404AA540& first, const RingIt_1404AA540& last);
};

static inline long long Offset_1404AA540(const RingIt_1404AA540& it)
{
    unsigned long long nIndex = it.nIndex;
    if (nIndex < it.pRing->nHead)
        nIndex += 0x201;
    return (long long)(nIndex - it.pRing->nHead);
}

// 0x00000001404AA540
RingIt_1404AA540 Ring_1404AA540::sub_00000001404AA540(const RingIt_1404AA540& first, const RingIt_1404AA540& last)
{
    unsigned long long nFirst = first.nIndex;
    unsigned long long nLast = last.nIndex;
    RingIt_1404AA540 tResult;
    tResult.pRing = this;
    if (nFirst == nLast)
    {
        tResult.nIndex = nFirst;
        return tResult;
    }

    RingIt_1404AA540 tEnd = { this, nTail };
    long long nAfter = Offset_1404AA540(tEnd) - Offset_1404AA540(last);
    long long nBefore = Offset_1404AA540(first);
    if (nBefore < nAfter)
    {
        unsigned long long nSrc = nFirst;
        unsigned long long nDst = nLast;
        while (nSrc != nHead)
        {
            nSrc = nSrc ? nSrc - 1 : 0x200;
            unsigned char nByte = aData[nSrc];
            nDst = nDst ? nDst - 1 : 0x200;
            aData[nDst] = nByte;
        }
        if (nHead != nDst)
        {
            nHead = nDst;
            if (nDst == nTail)
            {
                nTail = 0;
                nHead = 0;
            }
        }
        tResult.nIndex = nLast;
    }
    else
    {
        unsigned long long nDst = nFirst;
        unsigned long long nSrc = nLast;
        while (nSrc != nTail)
        {
            aData[nDst] = aData[nSrc];
            nDst = nDst == 0x200 ? 0 : nDst + 1;
            nSrc = nSrc == 0x200 ? 0 : nSrc + 1;
        }
        if (nDst != nTail)
        {
            nTail = nDst;
            if (nHead == nDst)
            {
                nTail = 0;
                nHead = 0;
            }
        }
        tResult.nIndex = nFirst;
    }
    return tResult;
}
