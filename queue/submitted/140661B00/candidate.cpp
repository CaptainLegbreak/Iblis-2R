struct Ring_0000000140661B00;

struct Iterator_0000000140661B00
{
    Ring_0000000140661B00* pRing;
    unsigned long long nIndex;
    Iterator_0000000140661B00(Ring_0000000140661B00* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
};

struct ConstIterator_0000000140661B00
{
    Ring_0000000140661B00* pRing;
    unsigned long long nIndex;
    ConstIterator_0000000140661B00(Ring_0000000140661B00* pOwner, unsigned long long nPosition) : pRing(pOwner), nIndex(nPosition) {}
    ConstIterator_0000000140661B00(const Iterator_0000000140661B00& it) : pRing(it.pRing), nIndex(it.nIndex) {}
};

struct Result_0000000140661B00
{
    void* pFirst;
    void* pSecond;
};

struct Ring_0000000140661B00
{
    unsigned long long nStart;
    Iterator_0000000140661B00 Begin() { return Iterator_0000000140661B00(this, nStart); }
    Iterator_0000000140661B00 End() { return Iterator_0000000140661B00(this, (nStart + 20) % 19); }
    Result_0000000140661B00 sub_0000000140662210(Iterator_0000000140661B00 itFirst, ConstIterator_0000000140661B00 itLast);   // 0x0000000140662210
    // iblis: differs the body takes this in rcx, a hidden result pointer in rdx and two iterators by address in r8 and r9
};

// 0x0000000140661B00
void sub_0000000140661B00(Ring_0000000140661B00* pRing)
{
    pRing->sub_0000000140662210(pRing->Begin(), pRing->End());
}
