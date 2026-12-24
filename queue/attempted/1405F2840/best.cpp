struct Item_1405F2840 { char aData[0x2E8]; };

void sub_00000001405E8EB0(Item_1405F2840* pItem);   // 0x00000001405E8EB0

struct Ring_1405F2840;

struct RingIterator_1405F2840
{
    Ring_1405F2840* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08

    Item_1405F2840& operator*() const;
    RingIterator_1405F2840& operator++()
    {
        ++nIndex;
        if (nIndex == 19)
            nIndex = 0;
        return *this;
    }
    bool operator!=(const RingIterator_1405F2840& tOther) const { return nIndex != tOther.nIndex; }
};

struct Ring_1405F2840
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F2840 aItems[19];              // 0x10

    RingIterator_1405F2840 begin() { RingIterator_1405F2840 tIt = { this, nHead }; return tIt; }
    RingIterator_1405F2840 end() { RingIterator_1405F2840 tIt = { this, nTail }; return tIt; }
};

inline Item_1405F2840& RingIterator_1405F2840::operator*() const { return pRing->aItems[nIndex]; }

// 0x00000001405F2840
void sub_00000001405F2840(Ring_1405F2840* pRing)
{
    RingIterator_1405F2840 tIt = pRing->begin();
    RingIterator_1405F2840 tEnd = pRing->end();
    while (tIt != tEnd)
    {
        sub_00000001405E8EB0(&*tIt);
        RingIterator_1405F2840 tNext = tIt;
        ++tNext;
        tIt = tNext;
    }
}
