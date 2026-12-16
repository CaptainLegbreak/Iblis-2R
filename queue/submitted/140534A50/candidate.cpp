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

struct ViewIter_140534A50
{
    char pad00[0x20];
    const Packed_140534A50* pView;  // 0x20
    unsigned long long nIndex;      // 0x28
    const Sparse_140534A50* aUnchecked[1]; // 0x30
};

// 0x0000000140534A50
bool sub_0000000140534A50(const ViewIter_140534A50* pIter)
{
    const Sparse_140534A50* const* pFirst = pIter->aUnchecked;
    const Sparse_140534A50* const* pLast = pIter->aUnchecked + 1;
    for (; pFirst != pLast; ++pFirst)
    {
        unsigned int nEntity = pIter->pView->pEntities[pIter->nIndex - 1];
        if (!(*pFirst)->Contains(nEntity))
            return false;
    }
    return true;
}
