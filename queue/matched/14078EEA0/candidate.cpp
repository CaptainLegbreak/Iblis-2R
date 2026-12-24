extern "C" long _InterlockedIncrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement)

struct D2UnkShared1407FFFC0
{
    void* pVtbl;
    volatile long nRefs;            // 0x08
};

struct D2UnkSharedPtr14078EEA0
{
    D2UnkShared1407FFFC0* p;

    D2UnkSharedPtr14078EEA0(const D2UnkSharedPtr14078EEA0& tOther) : p(tOther.p)
    {
        if (p != nullptr)
        {
            _InterlockedIncrement(&p->nRefs);
        }
    }
};

struct D2UnkOwner14078EEA0
{
    char pad00[0x38];
    D2UnkSharedPtr14078EEA0 pShared; // 0x38

    D2UnkSharedPtr14078EEA0 sub_000000014078EEA0() const;
};

// 0x000000014078EEA0
D2UnkSharedPtr14078EEA0 D2UnkOwner14078EEA0::sub_000000014078EEA0() const
{
    return pShared;
}
