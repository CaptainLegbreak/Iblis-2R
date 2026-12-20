// A deque of pointers, eight per block, with a power-of-two block map.
struct Deque_14057E890;

struct DequeIterator_14057E890
{
    Deque_14057E890* pDeque;     // 0x00
    unsigned long long nOffset;  // 0x08

    DequeIterator_14057E890(Deque_14057E890* pOwner, unsigned long long nOff) : pDeque(pOwner), nOffset(nOff) {}
    DequeIterator_14057E890& operator+=(unsigned long long nCount) { nOffset += nCount; return *this; }
    DequeIterator_14057E890 operator+(unsigned long long nCount) const
    {
        DequeIterator_14057E890 tResult = *this;
        tResult += nCount;
        return tResult;
    }
};

struct Deque_14057E890
{
    void*** ppMap;               // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void*& At(unsigned long long nOff)
    {
        return ppMap[(nOff / 8) & (nMapSize - 1)][nOff % 8];
    }

    DequeIterator_14057E890 Erase(DequeIterator_14057E890 tFirst, DequeIterator_14057E890 tLast);
};

// Erases [first, last), closing the hole from whichever end is nearer, and returns an iterator to the element after
// the erased range.
// 0x000000014057E890
DequeIterator_14057E890 Deque_14057E890::Erase(DequeIterator_14057E890 tFirst, DequeIterator_14057E890 tLast)
{
    unsigned long long nLast = tLast.nOffset;
    unsigned long long nFirst = tFirst.nOffset;
    unsigned long long nOff = nFirst - nOffset;
    unsigned long long nCount = nLast - nFirst;
    if (nCount != 0)
    {
        unsigned long long nEnd = nOffset + nSize;
        if (nOff < nEnd - nLast)
        {
            unsigned long long nBegin = nOffset;
            while (nFirst != nBegin)
            {
                --nFirst;
                --nLast;
                At(nLast) = At(nFirst);
            }
            nOffset += nCount;
            nSize -= nCount;
        }
        else
        {
            while (nLast != nEnd)
            {
                At(nFirst) = At(nLast);
                ++nLast;
                ++nFirst;
            }
            nSize -= nCount;
        }
    }
    return DequeIterator_14057E890(this, nOffset) + nOff;
}
