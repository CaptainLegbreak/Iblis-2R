// EnTT registry: all_of<Component>(entity) through the pool for the component's type index.

int sub_000000014054B1C0();   // 0x000000014054B1C0

struct Sparse_140801C90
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

struct PoolData_140801C90
{
    char pad00[0x20];
    Sparse_140801C90* pPool;        // 0x20
};

struct Registry_140801C90
{
    PoolData_140801C90* pPoolsBegin;    // 0x00
    PoolData_140801C90* pPoolsEnd;      // 0x08

    unsigned long long PoolCount() const
    {
        return pPoolsEnd - pPoolsBegin;
    }

    const Sparse_140801C90* PoolIfExists() const
    {
        const unsigned long long nIndex = (unsigned int)sub_000000014054B1C0();
        return (!(nIndex < PoolCount()) || !pPoolsBegin[nIndex].pPool) ? nullptr : pPoolsBegin[nIndex].pPool;
    }

    bool AllOf(unsigned int nEntity) const
    {
        const Sparse_140801C90* pPool = PoolIfExists();
        return pPool && pPool->Contains(nEntity);
    }
};

struct Owner_140801C90
{
    Registry_140801C90* pRegistry;      // 0x00

    bool Has(unsigned int nEntity) const;
};

// 0x0000000140801C90
bool Owner_140801C90::Has(unsigned int nEntity) const
{
    return pRegistry->AllOf(nEntity);
}
