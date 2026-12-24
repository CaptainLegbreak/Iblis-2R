struct Sparse_1404C61B0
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

struct Packed_1404C61B0
{
    unsigned int* pEntities;        // 0x00
};

struct Range_1404C5410
{
    void* pFirst;                   // 0x00
    void* pLast;                    // 0x08
};
struct Pos_1404C5410
{
    void* p00;                      // 0x00
    unsigned long long nLast;       // 0x08
};
struct Cur_1404C5410
{
    const Packed_1404C61B0* pView;  // 0x00
    unsigned long long nIndex;      // 0x08
};
struct ViewIter_1404C61B0
{
    Range_1404C5410 tRange;         // 0x00
    void* p10;                      // 0x10
    unsigned long long nLast;       // 0x18
    const Packed_1404C61B0* pView;  // 0x20
    unsigned long long nIndex;      // 0x28
    const Sparse_1404C61B0* aUnchecked[1]; // 0x30

    bool Valid() const
    {
        const Sparse_1404C61B0* const* pFirst = aUnchecked;
        const Sparse_1404C61B0* const* pLast = aUnchecked + 1;
        for (; pFirst != pLast; ++pFirst)
        {
            unsigned int nEntity = pView->pEntities[nIndex - 1];
            if (!(*pFirst)->Contains(nEntity))
                return false;
        }
        return true;
    }
};

bool sub_00000001404C61B0(const ViewIter_1404C61B0* pIter);   // 0x00000001404C61B0

// Default-constructs a view iterator: every member zero, then steps past entities that the other pools lack.
// 0x00000001404C5410
ViewIter_1404C61B0* sub_00000001404C5410(ViewIter_1404C61B0* pIter)
{
    pIter->aUnchecked[0] = nullptr;
    *(Pos_1404C5410*)&pIter->p10 = Pos_1404C5410{};
    const unsigned long long nLast = pIter->nLast;
    pIter->tRange = Range_1404C5410{};
    *(Cur_1404C5410*)&pIter->pView = Cur_1404C5410{};
    if (nLast != pIter->nIndex && !pIter->Valid())
    {
        while (nLast != --pIter->nIndex && !sub_00000001404C61B0(pIter))
        {
        }
    }
    return pIter;
}
