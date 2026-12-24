struct Visitor_1410B8400;

struct Target_1410B8400
{
    virtual void Slot0();
    virtual void Visit(Visitor_1410B8400* pVisitor);
};

struct Entry_1410B8400
{
    union                                       // 0x00
    {
        unsigned long long nTagged;             // pointer, tagged in bit 0
        unsigned char nTag;
    };
    char unk0x08[0x20];

    Target_1410B8400* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Target_1410B8400*>(nTagged & ~1ull);
        return reinterpret_cast<Target_1410B8400*>(this);
    }
};

struct Owner_1410B8400
{
    char unk0x00[0x18];
    Entry_1410B8400* pEntries;                  // 0x18
    unsigned long long nEntries;                // 0x20
};

// Calls Visit on every entry's target.
// 0x00000001410B8400
void sub_00000001410B8400(Owner_1410B8400* pThis, Visitor_1410B8400* pVisitor)
{
    for (unsigned long long i = 0; i < pThis->nEntries; ++i)
    {
        if (pThis->pEntries[i].Get())
            pThis->pEntries[i].Get()->Visit(pVisitor);
    }
}
