struct Triple_140E5B260
{
    long long nFirst;   // 0x00
    int nSecond;        // 0x08

    Triple_140E5B260(const Triple_140E5B260& tOther) : nFirst(tOther.nFirst), nSecond(tOther.nSecond) {}
};

struct Entry_140E5B260
{
    Triple_140E5B260 tValue;   // 0x00
};

struct Source_140E5B260
{
    char pad0[0x70];
    unsigned int nFlags;   // 0x70
};

struct Owner_140E5B260;
void sub_0000000140E941A0(Owner_140E5B260* pOwner, Triple_140E5B260 tValue);   // 0x0000000140E941A0

// 0x0000000140E5B260

void sub_0000000140E5B260(Owner_140E5B260* pOwner, Source_140E5B260* pSource)
{
    Entry_140E5B260* pEntries = (Entry_140E5B260*)(((unsigned long long)pOwner + 0xF8) & ~7ull);
    sub_0000000140E941A0(pOwner, pEntries[pSource->nFlags & 1].tValue);
}
