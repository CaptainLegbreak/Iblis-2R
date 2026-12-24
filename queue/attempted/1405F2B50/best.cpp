struct Item_1405F2B50 { char aData[0x2E8]; };

void sub_00000001405E8EB0(Item_1405F2B50* pItem);   // 0x00000001405E8EB0

struct Ring_1405F2B50;

struct RingIterator_1405F2B50
{
    Ring_1405F2B50* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08

    Item_1405F2B50& operator*() const;
    RingIterator_1405F2B50& operator++()
    {
        nIndex = nIndex + 1 == 3 ? 0 : nIndex + 1;
        return *this;
    }
    RingIterator_1405F2B50 operator++(int)
    {
        RingIterator_1405F2B50 tOld = *this;
        ++*this;
        return tOld;
    }
    bool operator!=(const RingIterator_1405F2B50& tOther) const { return nIndex != tOther.nIndex; }
};

struct Ring_1405F2B50
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F2B50 aItems[3];              // 0x10

    RingIterator_1405F2B50 begin() { RingIterator_1405F2B50 tIt = { this, nHead }; return tIt; }
    RingIterator_1405F2B50 end() { RingIterator_1405F2B50 tIt = { this, nTail }; return tIt; }
};

inline Item_1405F2B50& RingIterator_1405F2B50::operator*() const { return pRing->aItems[nIndex]; }

// 0x00000001405F2B50
void sub_00000001405F2B50(Ring_1405F2B50* pRing)
{
    for (RingIterator_1405F2B50 tIt = pRing->begin(); tIt != pRing->end(); tIt++)
        sub_00000001405E8EB0(&*tIt);
}
