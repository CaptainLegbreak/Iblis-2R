// Erases [first, last) from a 512-byte ring buffer (0x201 slots), shifting whichever side of the range is shorter;
// the ring becomes empty (head = tail = 0) when the shift meets the other end. Returns the iterator after the range.

struct Ring_1405187F0;

struct RingIt_1405187F0
{
    Ring_1405187F0* pRing;
    unsigned long long nIndex;
};

struct Ring_1405187F0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    unsigned char aData[0x201];             // 0x10

    RingIt_1405187F0 sub_00000001405187F0(const RingIt_1405187F0& first, const RingIt_1405187F0& last);
};

static inline long long Offset_1405187F0(const RingIt_1405187F0& it)
{
    unsigned long long nIndex = it.nIndex;
    if (nIndex < it.pRing->nHead)
        nIndex += 0x201;
    return (long long)(nIndex - it.pRing->nHead);
}

// 0x00000001405187F0
RingIt_1405187F0 Ring_1405187F0::sub_00000001405187F0(const RingIt_1405187F0& first, const RingIt_1405187F0& last)
{
    unsigned long long nFirst = first.nIndex;
    unsigned long long nLast = last.nIndex;
    RingIt_1405187F0 tResult;
    tResult.pRing = this;
    if (nFirst == nLast)
    {
        tResult.nIndex = nFirst;
        return tResult;
    }

    RingIt_1405187F0 tEnd = { this, nTail };
    long long nAfter = Offset_1405187F0(tEnd) - Offset_1405187F0(last);
    long long nBefore = Offset_1405187F0(first);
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
