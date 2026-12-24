struct Record_1404C0080
{
    char pad00[0x2C];
};

// Sparse set part of the table (pages of 256 slots).
struct Sparse_140698650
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

struct Table_1404C0080 : Sparse_140698650
{
    char pad18[0x38 - 0x18];
    Record_1404C0080* pRecords;             // 0x38
};

Table_1404C0080* Assure(void* pSource);   // 0x00000001404C7860
// iblis: differs the registry's Assure as a free function; it returns the pool's address either way
Record_1404C0080* sub_00000001404C0110(Table_1404C0080* pTable, void* pSource, unsigned int nHandle);   // 0x00000001404C0110

// Looks up a record by handle in an EnTT-style sparse table (page = bits 8-19, slot = low byte, 0xFFFFF in a slot's low
// 20 bits means empty); a miss goes to the slow path sub_00000001404C0110.
// Contains() and SparseRef() are separate inline helpers: the original reads the slot twice, once for the check and once
// for the index, which only happens when the second read comes from its own page lookup.
// 0x00000001404C0080
Record_1404C0080* sub_00000001404C0080(void* pSource, unsigned int nHandle)
{
    Table_1404C0080* pTable = Assure(pSource);
    if (pTable->Contains(nHandle))
    {
        return &pTable->pRecords[pTable->SparseRef(nHandle)];
    }
    return sub_00000001404C0110(pTable, pSource, nHandle);
}
