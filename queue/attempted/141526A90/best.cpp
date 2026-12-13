struct Sides_141526A90
{
    unsigned int nMask;                     // 0x00

    bool Any() const { return (unsigned char)nMask != 0; }
    bool Has(int nSide) const { return (nMask >> nSide) & 1; }
};

struct Layout_141526A90
{
    char pad00[0x10];                       // 0x00
    int nBase;                              // 0x10
    char pad14[0x1C];                       // 0x14
    Sides_141526A90 tSides;                 // 0x30
    int nTotal;                             // 0x34
};

// 0x0000000141526A90
void sub_0000000141526A90(Layout_141526A90* pLayout)
{
    const Sides_141526A90 tSides = pLayout->tSides;
    int nExtra = 0;
    if (tSides.Any())
    {
        if (tSides.Has(0))
            nExtra += 5;
        if (tSides.Has(1))
            nExtra += 5;
        if (tSides.Has(2))
            nExtra += 5;
        if (tSides.Has(3))
            nExtra += 5;
    }

    pLayout->nTotal = pLayout->nBase + nExtra;
}
