struct Triple_140E6AB50
{
    long long nFirst;   // 0x00
    int nSecond;        // 0x08

    Triple_140E6AB50(const Triple_140E6AB50& tOther) : nFirst(tOther.nFirst), nSecond(tOther.nSecond) {}
};

struct Entry_140E6AB50
{
    Triple_140E6AB50 tValue;   // 0x00
};

struct Source_140E6AB50
{
    char pad0[0x70];
    unsigned int nFlags;   // 0x70
};

struct Owner_140E6AB50;
void sub_0000000140EAE2C0(Owner_140E6AB50* pOwner, Triple_140E6AB50 tValue);   // 0x0000000140EAE2C0

// 0x0000000140E6AB50

void sub_0000000140E6AB50(Owner_140E6AB50* pOwner, Source_140E6AB50* pSource)
{
    Entry_140E6AB50* pEntries = (Entry_140E6AB50*)(((unsigned long long)pOwner + 0x98) & ~7ull);
    sub_0000000140EAE2C0(pOwner, pEntries[pSource->nFlags & 1].tValue);
}
