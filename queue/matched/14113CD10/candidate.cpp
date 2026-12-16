struct Visitor_14113CD10;

struct Target_14113CD10
{
    virtual void Slot0();
    virtual void Visit(Visitor_14113CD10* pVisitor);
};

struct Entry_14113CD10
{
    union                                       // 0x00
    {
        unsigned long long nTagged;             // pointer, tagged in bit 0
        unsigned char nTag;
    };
    char unk0x08[0x20];

    Target_14113CD10* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Target_14113CD10*>(nTagged & ~1ull);
        return reinterpret_cast<Target_14113CD10*>(this);
    }
};

struct Owner_14113CD10
{
    char unk0x00[0x48];
    Entry_14113CD10* pEntries;                  // 0x48
    unsigned long long nEntries;                // 0x50
};

// Calls Visit on every entry's target.
// 0x000000014113CD10
void sub_000000014113CD10(Owner_14113CD10* pThis, Visitor_14113CD10* pVisitor)
{
    for (unsigned long long i = 0; i < pThis->nEntries; ++i)
    {
        if (pThis->pEntries[i].Get())
            pThis->pEntries[i].Get()->Visit(pVisitor);
    }
}
