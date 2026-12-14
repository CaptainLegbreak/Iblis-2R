struct Item_140662490 { char aData[0x2E8]; };

void sub_00000001406587F0(Item_140662490* pItem);   // 0x00000001406587F0

struct Ring_140662490;

struct RingIterator_140662490
{
    Ring_140662490* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08

    Item_140662490& operator*() const;
    RingIterator_140662490& operator++()
    {
        nIndex = nIndex + 1 == 3 ? 0 : nIndex + 1;
        return *this;
    }
    RingIterator_140662490 operator++(int)
    {
        RingIterator_140662490 tOld = *this;
        ++*this;
        return tOld;
    }
    bool operator!=(const RingIterator_140662490& tOther) const { return nIndex != tOther.nIndex; }
};

struct Ring_140662490
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140662490 aItems[3];              // 0x10

    RingIterator_140662490 begin() { RingIterator_140662490 tIt = { this, nHead }; return tIt; }
    RingIterator_140662490 end() { RingIterator_140662490 tIt = { this, nTail }; return tIt; }
};

inline Item_140662490& RingIterator_140662490::operator*() const { return pRing->aItems[nIndex]; }

// 0x0000000140662490
void sub_0000000140662490(Ring_140662490* pRing)
{
    for (RingIterator_140662490 tIt = pRing->begin(); tIt != pRing->end(); tIt++)
        sub_00000001406587F0(&*tIt);
}
