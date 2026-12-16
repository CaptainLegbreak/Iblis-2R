struct Visitor_14113CA40;

struct Target_14113CA40
{
    virtual void Slot0();
    virtual void Visit(Visitor_14113CA40* pVisitor);
};

struct Entry_14113CA40
{
    union                                       // 0x00
    {
        unsigned long long nTagged;             // pointer, tagged in bit 0
        unsigned char nTag;
    };
    char unk0x08[0x20];

    Target_14113CA40* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Target_14113CA40*>(nTagged & ~1ull);
        return reinterpret_cast<Target_14113CA40*>(this);
    }
};

struct Owner_14113CA40
{
    char unk0x00[0x18];
    Entry_14113CA40* pEntries;                  // 0x18
    unsigned long long nEntries;                // 0x20
};

// Calls Visit on every entry's target.
// 0x000000014113CA40
void sub_000000014113CA40(Owner_14113CA40* pThis, Visitor_14113CA40* pVisitor)
{
    for (unsigned long long i = 0; i < pThis->nEntries; ++i)
    {
        if (pThis->pEntries[i].Get())
            pThis->pEntries[i].Get()->Visit(pVisitor);
    }
}
