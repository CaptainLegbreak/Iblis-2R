struct Sparse_140534A50
{
    char pad00[0x08];
    unsigned int** ppPages;         // 0x08
    unsigned int** ppPagesEnd;      // 0x10

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct Packed_140534A50
{
    unsigned int* pEntities;        // 0x00
};

struct Range_140533CB0
{
    void* pFirst;                   // 0x00
    void* pLast;                    // 0x08
};
struct Pos_140533CB0
{
    void* p00;                      // 0x00
    unsigned long long nLast;       // 0x08
};
struct Cur_140533CB0
{
    const Packed_140534A50* pView;  // 0x00
    unsigned long long nIndex;      // 0x08
};
struct ViewIter_140534A50
{
    Range_140533CB0 tRange;         // 0x00
    void* p10;                      // 0x10
    unsigned long long nLast;       // 0x18
    const Packed_140534A50* pView;  // 0x20
    unsigned long long nIndex;      // 0x28
    const Sparse_140534A50* aUnchecked[1]; // 0x30

    bool Valid() const
    {
        const Sparse_140534A50* const* pFirst = aUnchecked;
        const Sparse_140534A50* const* pLast = aUnchecked + 1;
        for (; pFirst != pLast; ++pFirst)
        {
            unsigned int nEntity = pView->pEntities[nIndex - 1];
            if (!(*pFirst)->Contains(nEntity))
                return false;
        }
        return true;
    }
};

bool sub_0000000140534A50(const ViewIter_140534A50* pIter);   // 0x0000000140534A50

// Default-constructs a view iterator: every member zero, then steps past entities that the other pools lack.
// 0x0000000140533CB0
ViewIter_140534A50* sub_0000000140533CB0(ViewIter_140534A50* pIter)
{
    pIter->aUnchecked[0] = nullptr;
    *(Pos_140533CB0*)&pIter->p10 = Pos_140533CB0{};
    const unsigned long long nLast = pIter->nLast;
    pIter->tRange = Range_140533CB0{};
    *(Cur_140533CB0*)&pIter->pView = Cur_140533CB0{};
    if (nLast != pIter->nIndex && !pIter->Valid())
    {
        while (nLast != --pIter->nIndex && !sub_0000000140534A50(pIter))
        {
        }
    }
    return pIter;
}
