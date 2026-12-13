struct Triple_140EDF530
{
    long long nFirst;   // 0x00
    int nSecond;        // 0x08

    Triple_140EDF530(const Triple_140EDF530& tOther) : nFirst(tOther.nFirst), nSecond(tOther.nSecond) {}
};

struct Entry_140EDF530
{
    Triple_140EDF530 tValue;   // 0x00
};

struct Source_140EDF530
{
    char pad0[0x70];
    unsigned int nFlags;   // 0x70
};

struct Owner_140EDF530;
void sub_0000000140F184D0(Owner_140EDF530* pOwner, Triple_140EDF530 tValue);   // 0x0000000140F184D0

// 0x0000000140EDF530

void sub_0000000140EDF530(Owner_140EDF530* pOwner, Source_140EDF530* pSource)
{
    Entry_140EDF530* pEntries = (Entry_140EDF530*)(((unsigned long long)pOwner + 0xF8) & ~7ull);
    sub_0000000140F184D0(pOwner, pEntries[pSource->nFlags & 1].tValue);
}
