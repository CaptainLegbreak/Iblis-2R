struct Record_1404E82F0
{
    char pad00[0x60];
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

struct Table_1404E82F0 : Sparse_140698650
{
    char pad18[0x38 - 0x18];
    Record_1404E82F0* pRecords;             // 0x38
};

Table_1404E82F0* sub_000000014051F3D0(void* pSource);   // 0x000000014051F3D0
// iblis: differs the registry's sub_000000014051F3D0 as a free function; it returns the pool's address either way
Record_1404E82F0* sub_00000001404E8380(Table_1404E82F0* pTable, void* pSource, unsigned int nHandle);   // 0x00000001404E8380

// Looks up a record by handle in an EnTT-style sparse table (page = bits 8-19, slot = low byte, 0xFFFFF in a slot's low
// 20 bits means empty); a miss goes to the slow path sub_00000001404E8380.
// Contains() and SparseRef() are separate inline helpers: the original reads the slot twice, once for the check and once
// for the index, which only happens when the second read comes from its own page lookup.
// 0x00000001404E82F0
Record_1404E82F0* sub_00000001404E82F0(void* pSource, unsigned int nHandle)
{
    Table_1404E82F0* pTable = sub_000000014051F3D0(pSource);
    if (pTable->Contains(nHandle))
    {
        return &pTable->pRecords[pTable->SparseRef(nHandle)];
    }
    return sub_00000001404E8380(pTable, pSource, nHandle);
}
