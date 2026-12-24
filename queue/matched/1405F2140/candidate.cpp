struct Ring_00000001405F2140;

struct Iterator_00000001405F2140
{
    Ring_00000001405F2140* pRing;
    unsigned long long nIndex;
    Iterator_00000001405F2140(Ring_00000001405F2140* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
};

struct ConstIterator_00000001405F2140
{
    Ring_00000001405F2140* pRing;
    unsigned long long nIndex;
    ConstIterator_00000001405F2140(Ring_00000001405F2140* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
    ConstIterator_00000001405F2140(const Iterator_00000001405F2140& it) : pRing(it.pRing), nIndex(it.nIndex) {}
};

struct Result_00000001405F2140
{
    void* pFirst;
    void* pSecond;
};

struct Ring_00000001405F2140
{
    unsigned long long nStart;
    Iterator_00000001405F2140 Begin() { return Iterator_00000001405F2140(this, nStart); }
    Iterator_00000001405F2140 End() { return Iterator_00000001405F2140(this, (nStart + 20) % 19); }
    Result_00000001405F2140 sub_00000001405F28D0(Iterator_00000001405F2140 itFirst, ConstIterator_00000001405F2140 itLast);   // 0x00000001405F28D0
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
};

// 0x00000001405F2140
void sub_00000001405F2140(Ring_00000001405F2140* pRing)
{
    pRing->sub_00000001405F28D0(pRing->Begin(), pRing->End());
}
