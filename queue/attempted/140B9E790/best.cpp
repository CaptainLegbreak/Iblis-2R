struct Entry_140B9E790
{
    char aData[0xE8];
};

void sub_0000000140B99010(Entry_140B9E790* pEntry);   // 0x0000000140B99010

struct Ring_140B9E790
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Entry_140B9E790 aEntries[101];          // 0x10

    struct __declspec(align(16)) Iterator
    {
        Ring_140B9E790* pRing;
        unsigned long long nIndex;

        Iterator(Ring_140B9E790* pRing_, unsigned long long nIndex_) : pRing(pRing_), nIndex(nIndex_) {}
        Entry_140B9E790& operator*() const { return pRing->aEntries[nIndex]; }
        Iterator& operator++()
        {
            ++nIndex;
            if (nIndex == 101)
                nIndex = 0;
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator old = *this;
            ++*this;
            return old;
        }
        Iterator Next() const
        {
            Iterator n = *this;
            ++n.nIndex;
            if (n.nIndex == 101)
                n.nIndex = 0;
            return n;
        }
        bool operator!=(const Iterator& other) const { return nIndex != other.nIndex; }
    };

    Iterator begin() { return Iterator(this, nHead); }
    Iterator end() { return Iterator(this, nTail); }
};

// Runs 0x140B99010 on every queued entry of the ring, oldest first.
// 0x0000000140B9E790
void sub_0000000140B9E790(Ring_140B9E790* pRing)
{
    Ring_140B9E790::Iterator it = pRing->begin();
    Ring_140B9E790::Iterator end = pRing->end();
    while (it != end)
    {
        sub_0000000140B99010(&*it);
        it = it.Next();
    }
}
