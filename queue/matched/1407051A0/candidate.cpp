// iblis: std:c++17
#include <utility>

// EnTT's basic_sparse_set (3.8 layout): 20-bit entity ids, 256-entry sparse pages, page index in bits 8..19.
class SparseSet_1407051A0
{
public:
    // The packed array seen as a range from its end back to its start, as EnTT's iterator walks it.
    struct Iterator
    {
        unsigned int* const* ppPacked;
        long long nIndex;

        bool operator!=(const Iterator& tOther) const { return nIndex != tOther.nIndex; }
        Iterator& operator++() { --nIndex; return *this; }
        unsigned int operator*() const { return (*ppPacked)[nIndex - 1]; }
    };

    virtual void swap_at(unsigned long long nFrom, unsigned long long nTo);

    Iterator begin() const { return Iterator{ &pPacked, pPackedEnd - pPacked }; }
    Iterator end() const { return Iterator{ &pPacked, 0 }; }
    unsigned long long size() const { return pPackedEnd - pPacked; }

    bool contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }

    void swap(unsigned int nLeft, unsigned int nRight)
    {
        unsigned int& nFrom = ppPages[((unsigned long long)nLeft >> 8) & 0xFFF][nLeft & 0xFF];
        unsigned int& nTo = ppPages[((unsigned long long)nRight >> 8) & 0xFFF][nRight & 0xFF];
        const unsigned long long nFromIndex = nFrom;
        const unsigned long long nToIndex = nTo;
        std::swap(nFrom, nTo);
        std::swap(pPacked[nFromIndex], pPacked[nToIndex]);
        swap_at(nFromIndex, nToIndex);
    }

    void respect(const SparseSet_1407051A0& tOther);

    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    unsigned int** ppPagesCapacity;     // 0x18
    unsigned int* pPacked;              // 0x20
    unsigned int* pPackedEnd;           // 0x28
    unsigned int* pPackedCapacity;      // 0x30
};

// Orders this set's entities like those of the other set, the shared ones at the end.
// 0x00000001407051A0
void SparseSet_1407051A0::respect(const SparseSet_1407051A0& tOther)
{
    const Iterator tTo = tOther.end();
    Iterator tFrom = tOther.begin();
    unsigned long long nPos = size() - 1;
    while (nPos && tFrom != tTo)
    {
        if (contains(*tFrom))
        {
            if (*tFrom != pPacked[nPos])
                swap(pPacked[nPos], *tFrom);
            --nPos;
        }
        ++tFrom;
    }
}
