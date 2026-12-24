// The first iterator of a two-pool entity view: it walks the leading pool's entities from the back and skips those
// the other pool lacks.
struct Packed_1404C61B0
{
    unsigned int* pEntities;        // 0x00
    unsigned int* pEntitiesEnd;     // 0x08
};

struct Pool_140844780
{
    char pad00[0x08];
    unsigned int** ppPages;         // 0x08
    unsigned int** ppPagesEnd;      // 0x10
    char pad18[0x08];
    Packed_1404C61B0 tPacked;       // 0x20

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct PackedIter_140844780
{
    const Packed_1404C61B0* pPacked;    // 0x00
    long long nOffset;                  // 0x08
};

inline PackedIter_140844780 PackedBegin_140844780(const Packed_1404C61B0* pPacked)
{
    return PackedIter_140844780{ pPacked, pPacked->pEntitiesEnd - pPacked->pEntities };
}

inline PackedIter_140844780 PackedEnd_140844780(const Packed_1404C61B0* pPacked)
{
    return PackedIter_140844780{ pPacked, 0 };
}

struct ViewIter_1404C61B0
{
    PackedIter_140844780 tFirst;        // 0x00
    PackedIter_140844780 tLast;         // 0x10
    PackedIter_140844780 tIt;           // 0x20
    const Pool_140844780* aUnchecked[1]; // 0x30

    ViewIter_1404C61B0() : tFirst(), tLast(), tIt(), aUnchecked() {}
    ViewIter_1404C61B0(PackedIter_140844780 tFrom, PackedIter_140844780 tTo, PackedIter_140844780 tAt, const Pool_140844780* const (&aOther)[1]);

    bool Valid() const
    {
        const Pool_140844780* const* pFirst = aUnchecked;
        const Pool_140844780* const* pLast = aUnchecked + 1;
        for (; pFirst != pLast; ++pFirst)
        {
            unsigned int nEntity = tIt.pPacked->pEntities[tIt.nOffset - 1];
            if (!(*pFirst)->Contains(nEntity))
                return false;
        }
        return true;
    }
};

bool sub_00000001404C61B0(const ViewIter_1404C61B0* pIter);   // 0x00000001404C61B0

inline ViewIter_1404C61B0::ViewIter_1404C61B0(PackedIter_140844780 tFrom, PackedIter_140844780 tTo, PackedIter_140844780 tAt, const Pool_140844780* const (&aOther)[1])
    : tFirst(tFrom), tLast(tTo), tIt(tAt)
{
    aUnchecked[0] = aOther[0];
    if (tAt.nOffset != tTo.nOffset && !sub_00000001404C61B0(this))
    {
        while (--tIt.nOffset != tTo.nOffset && !Valid())
        {
        }
    }
}

struct View_140844780
{
    const Pool_140844780* pSecond;      // 0x00
    const Pool_140844780* pFirst;       // 0x08
    char aFilter[0x08];                 // 0x10
    const Pool_140844780* pLeading;     // 0x18

    ViewIter_1404C61B0 begin() const;
};

inline ViewIter_1404C61B0 MakeIter_140844780(const Pool_140844780* pLeading, const Pool_140844780* pFirst, const Pool_140844780* pSecond)
{
    const PackedIter_140844780 tFrom = PackedBegin_140844780(&pLeading->tPacked);
    const PackedIter_140844780 tTo = PackedEnd_140844780(&pLeading->tPacked);
    const PackedIter_140844780 tAt = PackedBegin_140844780(&pLeading->tPacked);
    const Pool_140844780* aOther[1] = {};
    unsigned int nPos = 0;
    if (pFirst != pLeading)
        aOther[nPos++] = pFirst;
    if (pSecond != pLeading)
        aOther[nPos++] = pSecond;
    return ViewIter_1404C61B0(tFrom, tTo, tAt, aOther);
}

// 0x0000000140844780
ViewIter_1404C61B0 View_140844780::begin() const
{
    return pLeading ? MakeIter_140844780(pLeading, pFirst, pSecond) : ViewIter_1404C61B0();
}
