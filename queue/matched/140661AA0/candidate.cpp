struct Ring_0000000140661AA0;

struct Iterator_0000000140661AA0
{
    Ring_0000000140661AA0* pRing;
    unsigned long long nIndex;
    Iterator_0000000140661AA0(Ring_0000000140661AA0* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
};

struct ConstIterator_0000000140661AA0
{
    Ring_0000000140661AA0* pRing;
    unsigned long long nIndex;
    ConstIterator_0000000140661AA0(Ring_0000000140661AA0* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
    ConstIterator_0000000140661AA0(const Iterator_0000000140661AA0& it) : pRing(it.pRing), nIndex(it.nIndex) {}
};

struct Result_0000000140661AA0
{
    void* pFirst;
    void* pSecond;
};

struct Ring_0000000140661AA0
{
    unsigned long long nStart;
    Iterator_0000000140661AA0 Begin() { return Iterator_0000000140661AA0(this, nStart); }
    Iterator_0000000140661AA0 End() { return Iterator_0000000140661AA0(this, (nStart + 4) % 3); }
    Result_0000000140661AA0 sub_0000000140662520(Iterator_0000000140661AA0 itFirst, ConstIterator_0000000140661AA0 itLast);   // 0x0000000140662520
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
};

// 0x0000000140661AA0
void sub_0000000140661AA0(Ring_0000000140661AA0* pRing)
{
    pRing->sub_0000000140662520(pRing->Begin(), pRing->End());
}
