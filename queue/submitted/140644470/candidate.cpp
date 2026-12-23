// EnTT-style all_of for two component types: true when the entity is in both components' storages (each looked up
// by its type sequence number; a missing storage means false).
// Element access of the original's container class (reads the data pointer through the object).
template<class T, class I> __forceinline T& At(T* pData, I nIndex) { T* pLocal = pData; T*& rData = pLocal; return rData[nIndex]; }
int sub_00000001405B9C90();   // 0x00000001405B9C90
int sub_00000001401B5A80();   // 0x00000001401B5A80

struct SparseSet_140644470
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

struct PoolData_140644470
{
    char pad00[0x20];
    SparseSet_140644470* pPool;     // 0x20
};

struct Registry_140644470
{
    PoolData_140644470* pPools;     // 0x00
    PoolData_140644470* pPoolsEnd;  // 0x08

    const SparseSet_140644470* assure(unsigned long long nIndex) const
    {
        if (nIndex < (unsigned long long)(pPoolsEnd - pPools) && At(pPools, nIndex).pPool)
            return At(pPools, nIndex).pPool;
        return nullptr;
    }

    bool all_of(unsigned int nEntity) const
    {
        return [nEntity](const SparseSet_140644470* pFirst, const SparseSet_140644470* pSecond)
        {
            return (pFirst && pFirst->contains(nEntity)) && (pSecond && pSecond->contains(nEntity));
        }(assure((unsigned int)sub_00000001401B5A80()), assure((unsigned int)sub_00000001405B9C90()));
    }
};

struct Context_140644470
{
    Registry_140644470* pRegistry;  // 0x00

    bool HasComponents(unsigned int nEntity) const;
};

// 0x0000000140644470
bool Context_140644470::HasComponents(unsigned int nEntity) const
{
    return pRegistry->all_of(nEntity);
}
