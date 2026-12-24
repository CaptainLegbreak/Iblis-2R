struct Visitor_1410B86D0;

struct Target_1410B86D0
{
    virtual void Slot0();
    virtual void Visit(Visitor_1410B86D0* pVisitor);
};

struct Entry_1410B86D0
{
    union                                       // 0x00
    {
        unsigned long long nTagged;             // pointer, tagged in bit 0
        unsigned char nTag;
    };
    char unk0x08[0x20];

    Target_1410B86D0* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Target_1410B86D0*>(nTagged & ~1ull);
        return reinterpret_cast<Target_1410B86D0*>(this);
    }
};

struct Owner_1410B86D0
{
    char unk0x00[0x48];
    Entry_1410B86D0* pEntries;                  // 0x48
    unsigned long long nEntries;                // 0x50
};

// Calls Visit on every entry's target.
// 0x00000001410B86D0
void sub_00000001410B86D0(Owner_1410B86D0* pThis, Visitor_1410B86D0* pVisitor)
{
    for (unsigned long long i = 0; i < pThis->nEntries; ++i)
    {
        if (pThis->pEntries[i].Get())
            pThis->pEntries[i].Get()->Visit(pVisitor);
    }
}
