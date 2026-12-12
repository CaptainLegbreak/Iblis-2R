extern "C" long _InterlockedIncrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement)

struct D2UnkShared1407FFFC0
{
    void* pVtbl;
    volatile long nRefs;            // 0x08
};

struct D2UnkSharedPtr1407FFFC0
{
    D2UnkShared1407FFFC0* p;

    D2UnkSharedPtr1407FFFC0(const D2UnkSharedPtr1407FFFC0& tOther) : p(tOther.p)
    {
        if (p != nullptr)
        {
            _InterlockedIncrement(&p->nRefs);
        }
    }
};

struct D2UnkOwner1407FFFC0
{
    char pad00[0x38];
    D2UnkSharedPtr1407FFFC0 pShared; // 0x38

    D2UnkSharedPtr1407FFFC0 sub_00000001407FFFC0() const;
};

// 0x00000001407FFFC0
D2UnkSharedPtr1407FFFC0 D2UnkOwner1407FFFC0::sub_00000001407FFFC0() const
{
    return pShared;
}
