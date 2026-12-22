struct Record_14052E920
{
    char pad00[0x2C];
};

// Sparse set part of the table (pages of 256 slots).
struct Sparse_1407082A0
{
    char pad00[0x08];
    unsigned int** ppPages;
    unsigned int** ppPagesEnd;

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return ppPages[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct Table_14052E920 : Sparse_1407082A0
{
    char pad18[0x38 - 0x18];
    Record_14052E920* pRecords;             // 0x38
};

Table_14052E920* Assure(void* pSource);   // 0x0000000140536100
// iblis: differs the registry's Assure as a free function; it returns the pool's address either way
Record_14052E920* sub_000000014052E9B0(Table_14052E920* pTable, void* pSource, unsigned int nHandle);   // 0x000000014052E9B0

// Looks up a record by handle in an EnTT-style sparse table (page = bits 8-19, slot = low byte, 0xFFFFF in a slot's low
// 20 bits means empty); a miss goes to the slow path sub_000000014052E9B0.
// Contains() and SparseRef() are separate inline helpers: the original reads the slot twice, once for the check and once
// for the index, which only happens when the second read comes from its own page lookup.
// 0x000000014052E920
Record_14052E920* sub_000000014052E920(void* pSource, unsigned int nHandle)
{
    Table_14052E920* pTable = Assure(pSource);
    if (pTable->Contains(nHandle))
    {
        return &pTable->pRecords[pTable->SparseRef(nHandle)];
    }
    return sub_000000014052E9B0(pTable, pSource, nHandle);
}
