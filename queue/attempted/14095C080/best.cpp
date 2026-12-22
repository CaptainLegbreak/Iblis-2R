// A type id: the first call takes the next number from the shared counter.
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// A pool's sparse index: pages of 256 slots, each slot's low 20 bits the dense position (all ones: empty).
struct Pool_14095C080
{
    char pad00[0x08];
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
};

struct PoolEntry_14095C080
{
    char pad00[0x20];
    Pool_14095C080* pPool;                  // 0x20
};

struct Registry_14095C080
{
    PoolEntry_14095C080* pBegin;            // 0x00
    PoolEntry_14095C080* pEnd;              // 0x08
};

// Counts the entity when it has the component and returns false once more than eight have been counted.
// 0x000000014095C080
bool sub_000000014095C080(Registry_14095C080* pRegistry, unsigned int nEntity, unsigned int* pCount)
{
    unsigned long long nKey = nEntity;
    static unsigned int s_nId = g_0000000141F6C978++;
    unsigned long long nId = s_nId;
    if (nId < static_cast<unsigned long long>(pRegistry->pEnd - pRegistry->pBegin))
    {
        Pool_14095C080* pPool = pRegistry->pBegin[nId].pPool;
        if (pPool)
        {
            unsigned long long nPage = (nKey >> 8) & 0xFFF;
            if (nPage < static_cast<unsigned long long>(pPool->ppPagesEnd - pPool->ppPagesBegin))
            {
                unsigned int* pPage = pPool->ppPagesBegin[nPage];
                if (pPage && (pPage[nKey & 0xFF] & 0xFFFFF) != 0xFFFFF)
                {
                    if (++*pCount > 8)
                        return false;
                }
            }
        }
    }
    return true;
}
