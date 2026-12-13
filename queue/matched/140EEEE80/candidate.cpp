struct Triple_140EEEE80
{
    long long nFirst;   // 0x00
    int nSecond;        // 0x08

    Triple_140EEEE80(const Triple_140EEEE80& tOther) : nFirst(tOther.nFirst), nSecond(tOther.nSecond) {}
};

struct Entry_140EEEE80
{
    Triple_140EEEE80 tValue;   // 0x00
};

struct Source_140EEEE80
{
    char pad0[0x70];
    unsigned int nFlags;   // 0x70
};

struct Owner_140EEEE80;
void sub_0000000140F325F0(Owner_140EEEE80* pOwner, Triple_140EEEE80 tValue);   // 0x0000000140F325F0

// 0x0000000140EEEE80

void sub_0000000140EEEE80(Owner_140EEEE80* pOwner, Source_140EEEE80* pSource)
{
    Entry_140EEEE80* pEntries = (Entry_140EEEE80*)(((unsigned long long)pOwner + 0x98) & ~7ull);
    sub_0000000140F325F0(pOwner, pEntries[pSource->nFlags & 1].tValue);
}
