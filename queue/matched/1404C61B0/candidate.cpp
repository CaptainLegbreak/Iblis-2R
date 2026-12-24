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

struct ViewIter_1404C61B0
{
    char pad00[0x20];
    const Packed_1404C61B0* pView;  // 0x20
    unsigned long long nIndex;      // 0x28
    const Sparse_1404C61B0* aUnchecked[1]; // 0x30
};

// 0x00000001404C61B0
bool sub_00000001404C61B0(const ViewIter_1404C61B0* pIter)
{
    const Sparse_1404C61B0* const* pFirst = pIter->aUnchecked;
    const Sparse_1404C61B0* const* pLast = pIter->aUnchecked + 1;
    for (; pFirst != pLast; ++pFirst)
    {
        unsigned int nEntity = pIter->pView->pEntities[pIter->nIndex - 1];
        if (!(*pFirst)->Contains(nEntity))
            return false;
    }
    return true;
}
