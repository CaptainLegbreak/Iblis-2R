struct Item_140662180 { char aData[0x2E8]; };

void sub_00000001406587F0(Item_140662180* pItem);   // 0x00000001406587F0

struct Ring_140662180;

struct RingIterator_140662180
{
    Ring_140662180* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08

    Item_140662180& operator*() const;
    RingIterator_140662180& operator++()
    {
        ++nIndex;
        if (nIndex == 19)
            nIndex = 0;
        return *this;
    }
    bool operator!=(const RingIterator_140662180& tOther) const { return nIndex != tOther.nIndex; }
};

struct Ring_140662180
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140662180 aItems[19];              // 0x10

    RingIterator_140662180 begin() { RingIterator_140662180 tIt = { this, nHead }; return tIt; }
    RingIterator_140662180 end() { RingIterator_140662180 tIt = { this, nTail }; return tIt; }
};

inline Item_140662180& RingIterator_140662180::operator*() const { return pRing->aItems[nIndex]; }

// 0x0000000140662180
void sub_0000000140662180(Ring_140662180* pRing)
{
    RingIterator_140662180 tIt = pRing->begin();
    RingIterator_140662180 tEnd = pRing->end();
    while (tIt != tEnd)
    {
        sub_00000001406587F0(&*tIt);
        RingIterator_140662180 tNext = tIt;
        ++tNext;
        tIt = tNext;
    }
}
