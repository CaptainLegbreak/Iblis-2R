extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2UnknownStrc
{
    char unk0x00[0x38];
    void** pEntries;                       // 0x38
};

// 0x0000000140538A10
void sub_0000000140538A10(D2UnknownStrc* pThis, long long nFirst, long long nSecond)
{
    void** pEntries = pThis->pEntries;
    void** pSecond = &pEntries[nSecond];
    void** pFirst = &pEntries[nFirst];
    void* tSecond = *pSecond;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder { void* value; };
    Holder tFirst;
    tFirst.value = *pFirst;
    *pFirst = tSecond;
    // non-original: compiler barrier, keeps the original order of the two stores
    _ReadWriteBarrier();
    *pSecond = tFirst.value;
}
