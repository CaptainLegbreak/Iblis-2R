// Ported by tools/clone_port.py from the verified 0x0000000140698650 (sub_0000000140698650): the same code once relocations are masked.
struct Component_1404E7C70
{
    char pad00[0xD0];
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

struct Pool_1404E7C70 : Sparse_140698650
{
    char pad18[0x38 - 0x18];
    Component_1404E7C70* pRecords;             // 0x38
};

Pool_1404E7C70* Assure(void* pSource);   // 0x0000000140512370
Component_1404E7C70* sub_00000001404E7C70(Pool_1404E7C70* pPool, void* pRegistry, unsigned int nEntity);   // 0x00000001404E7C70

// Looks up a record by handle in an EnTT-style sparse table (page = bits 8-19, slot = low byte, 0xFFFFF in a slot's low
// 20 bits means empty); a miss goes to the slow path sub_00000001404E7C70.
// Contains() and SparseRef() are separate inline helpers: the original reads the slot twice, once for the check and once
// for the index, which only happens when the second read comes from its own page lookup.
// 0x00000001404E80B0
Component_1404E7C70* sub_00000001404E80B0(void* pSource, unsigned int nHandle)
{
    Pool_1404E7C70* pTable = Assure(pSource);
    if (pTable->Contains(nHandle))
    {
        return &pTable->pRecords[pTable->SparseRef(nHandle)];
    }
    return sub_00000001404E7C70(pTable, pSource, nHandle);
}
