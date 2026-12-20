// EnTT registry: all_of<Component>(entity) through the pool for the component's type index.

int sub_00000001405B9C90();   // 0x00000001405B9C90

struct Sparse_140872ED0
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

struct PoolData_140872ED0
{
    char pad00[0x20];
    Sparse_140872ED0* pPool;        // 0x20
};

struct Registry_140872ED0
{
    PoolData_140872ED0* pPoolsBegin;    // 0x00
    PoolData_140872ED0* pPoolsEnd;      // 0x08

    unsigned long long PoolCount() const
    {
        return pPoolsEnd - pPoolsBegin;
    }

    const Sparse_140872ED0* PoolIfExists() const
    {
        const unsigned long long nIndex = (unsigned int)sub_00000001405B9C90();
        return (!(nIndex < PoolCount()) || !pPoolsBegin[nIndex].pPool) ? nullptr : pPoolsBegin[nIndex].pPool;
    }

    bool AllOf(unsigned int nEntity) const
    {
        const Sparse_140872ED0* pPool = PoolIfExists();
        return pPool && pPool->Contains(nEntity);
    }
};

struct Owner_140872ED0
{
    Registry_140872ED0* pRegistry;      // 0x00

    bool Has(unsigned int nEntity) const;
};

// 0x0000000140872ED0
bool Owner_140872ED0::Has(unsigned int nEntity) const
{
    return pRegistry->AllOf(nEntity);
}
