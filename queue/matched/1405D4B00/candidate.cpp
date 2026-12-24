// EnTT-style all_of for two component types: true when the entity is in both components' storages (each looked up
// by its type sequence number; a missing storage means false).
// Element access of the original's container class (reads the data pointer through the object).
template<class T, class I> __forceinline T& At(T* pData, I nIndex) { T* pLocal = pData; T*& rData = pLocal; return rData[nIndex]; }
int sub_000000014054B1C0();   // 0x000000014054B1C0
int sub_0000000140178130();   // 0x0000000140178130

struct SparseSet_1405D4B00
{
    char pad00[0x08];
    unsigned int** ppPages;         // 0x08
    unsigned int** ppPagesEnd;      // 0x10

    __forceinline bool contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && At(ppPages, nPage) && (At(ppPages, nPage)[nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct PoolData_1405D4B00
{
    char pad00[0x20];
    SparseSet_1405D4B00* pPool;     // 0x20
};

struct Registry_1405D4B00
{
    PoolData_1405D4B00* pPools;     // 0x00
    PoolData_1405D4B00* pPoolsEnd;  // 0x08

    const SparseSet_1405D4B00* assure(unsigned long long nIndex) const
    {
        if (nIndex < (unsigned long long)(pPoolsEnd - pPools) && At(pPools, nIndex).pPool)
            return At(pPools, nIndex).pPool;
        return nullptr;
    }

    bool all_of(unsigned int nEntity) const
    {
        return [nEntity](const SparseSet_1405D4B00* pFirst, const SparseSet_1405D4B00* pSecond)
        {
            return (pFirst && pFirst->contains(nEntity)) && (pSecond && pSecond->contains(nEntity));
        }(assure((unsigned int)sub_0000000140178130()), assure((unsigned int)sub_000000014054B1C0()));
    }
};

struct Context_1405D4B00
{
    Registry_1405D4B00* pRegistry;  // 0x00

    bool HasComponents(unsigned int nEntity) const;
};

// 0x00000001405D4B00
bool Context_1405D4B00::HasComponents(unsigned int nEntity) const
{
    return pRegistry->all_of(nEntity);
}
