struct Ring_00000001405F20E0;

struct Iterator_00000001405F20E0
{
    Ring_00000001405F20E0* pRing;
    unsigned long long nIndex;
    Iterator_00000001405F20E0(Ring_00000001405F20E0* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
};

struct ConstIterator_00000001405F20E0
{
    Ring_00000001405F20E0* pRing;
    unsigned long long nIndex;
    ConstIterator_00000001405F20E0(Ring_00000001405F20E0* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
    ConstIterator_00000001405F20E0(const Iterator_00000001405F20E0& it) : pRing(it.pRing), nIndex(it.nIndex) {}
};

struct Result_00000001405F20E0
{
    void* pFirst;
    void* pSecond;
};

struct Ring_00000001405F20E0
{
    unsigned long long nStart;
    Iterator_00000001405F20E0 Begin() { return Iterator_00000001405F20E0(this, nStart); }
    Iterator_00000001405F20E0 End() { return Iterator_00000001405F20E0(this, (nStart + 4) % 3); }
    Result_00000001405F20E0 sub_00000001405F2BE0(Iterator_00000001405F20E0 itFirst, ConstIterator_00000001405F20E0 itLast);   // 0x00000001405F2BE0
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
};

// 0x00000001405F20E0
void sub_00000001405F20E0(Ring_00000001405F20E0* pRing)
{
    pRing->sub_00000001405F2BE0(pRing->Begin(), pRing->End());
}
