// The first iterator of a two-pool entity view: it walks the leading pool's entities from the back and skips those
// the other pool lacks.
struct Packed_140534A50
{
    unsigned int* pEntities;        // 0x00
    unsigned int* pEntitiesEnd;     // 0x08
};

struct Pool_1408B5B80
{
    char pad00[0x08];
    unsigned int** ppPages;         // 0x08
    unsigned int** ppPagesEnd;      // 0x10
    char pad18[0x08];
    Packed_140534A50 tPacked;       // 0x20

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct PackedIter_1408B5B80
{
    const Packed_140534A50* pPacked;    // 0x00
    long long nOffset;                  // 0x08
};

inline PackedIter_1408B5B80 PackedBegin_1408B5B80(const Packed_140534A50* pPacked)
{
    return PackedIter_1408B5B80{ pPacked, pPacked->pEntitiesEnd - pPacked->pEntities };
}

inline PackedIter_1408B5B80 PackedEnd_1408B5B80(const Packed_140534A50* pPacked)
{
    return PackedIter_1408B5B80{ pPacked, 0 };
}

struct ViewIter_140534A50
{
    PackedIter_1408B5B80 tFirst;        // 0x00
    PackedIter_1408B5B80 tLast;         // 0x10
    PackedIter_1408B5B80 tIt;           // 0x20
    const Pool_1408B5B80* aUnchecked[1]; // 0x30

    ViewIter_140534A50() : tFirst(), tLast(), tIt(), aUnchecked() {}
    ViewIter_140534A50(PackedIter_1408B5B80 tFrom, PackedIter_1408B5B80 tTo, PackedIter_1408B5B80 tAt, const Pool_1408B5B80* const (&aOther)[1]);

    bool Valid() const
    {
        const Pool_1408B5B80* const* pFirst = aUnchecked;
        const Pool_1408B5B80* const* pLast = aUnchecked + 1;
        for (; pFirst != pLast; ++pFirst)
        {
            unsigned int nEntity = tIt.pPacked->pEntities[tIt.nOffset - 1];
            if (!(*pFirst)->Contains(nEntity))
                return false;
        }
        return true;
    }
};

bool sub_0000000140534A50(const ViewIter_140534A50* pIter);   // 0x0000000140534A50

inline ViewIter_140534A50::ViewIter_140534A50(PackedIter_1408B5B80 tFrom, PackedIter_1408B5B80 tTo, PackedIter_1408B5B80 tAt, const Pool_1408B5B80* const (&aOther)[1])
    : tFirst(tFrom), tLast(tTo), tIt(tAt)
{
    aUnchecked[0] = aOther[0];
    if (tAt.nOffset != tTo.nOffset && !sub_0000000140534A50(this))
    {
        while (--tIt.nOffset != tTo.nOffset && !Valid())
        {
        }
    }
}

struct View_1408B5B80
{
    const Pool_1408B5B80* pSecond;      // 0x00
    const Pool_1408B5B80* pFirst;       // 0x08
    char aFilter[0x08];                 // 0x10
    const Pool_1408B5B80* pLeading;     // 0x18

    ViewIter_140534A50 begin() const;
};

inline ViewIter_140534A50 MakeIter_1408B5B80(const Pool_1408B5B80* pLeading, const Pool_1408B5B80* pFirst, const Pool_1408B5B80* pSecond)
{
    const PackedIter_1408B5B80 tFrom = PackedBegin_1408B5B80(&pLeading->tPacked);
    const PackedIter_1408B5B80 tTo = PackedEnd_1408B5B80(&pLeading->tPacked);
    const PackedIter_1408B5B80 tAt = PackedBegin_1408B5B80(&pLeading->tPacked);
    const Pool_1408B5B80* aOther[1] = {};
    unsigned int nPos = 0;
    if (pFirst != pLeading)
        aOther[nPos++] = pFirst;
    if (pSecond != pLeading)
        aOther[nPos++] = pSecond;
    return ViewIter_140534A50(tFrom, tTo, tAt, aOther);
}

// 0x00000001408B5B80
ViewIter_140534A50 View_1408B5B80::begin() const
{
    return pLeading ? MakeIter_1408B5B80(pLeading, pFirst, pSecond) : ViewIter_140534A50();
}
