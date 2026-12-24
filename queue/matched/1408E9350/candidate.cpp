// A type id: the first call takes the next number from the shared counter.
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4

// A pool's sparse index: pages of 256 slots, each slot's low 20 bits the dense position (all ones: empty).
struct Pool_1408E9350
{
    char pad00[0x08];
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
};

struct PoolEntry_1408E9350
{
    char pad00[0x20];
    Pool_1408E9350* pPool;                  // 0x20
};

struct Registry_1408E9350
{
    PoolEntry_1408E9350* pBegin;            // 0x00
    PoolEntry_1408E9350* pEnd;              // 0x08
};

// Counts the entity when it has the component and returns false once more than eight have been counted.
// 0x00000001408E9350
bool sub_00000001408E9350(Registry_1408E9350* pRegistry, unsigned int nEntity, unsigned int* pCount)
{

    static unsigned int s_nId = g_0000000141E7D6F4++;
    unsigned long long nId = s_nId;
    if (nId < static_cast<unsigned long long>(pRegistry->pEnd - pRegistry->pBegin))
    {
        Pool_1408E9350* pPool = pRegistry->pBegin[nId].pPool;
        if (pPool)
        {
            unsigned long long nPage = ((nEntity) >> 8) & 0xFFF;
            if (nPage < static_cast<unsigned long long>(pPool->ppPagesEnd - pPool->ppPagesBegin))
            {
                unsigned int* pPage = pPool->ppPagesBegin[nPage];
                if (pPage && (pPage[(nEntity) & 0xFF] & 0xFFFFF) != 0xFFFFF)
                {
                    if (++*pCount > 8)
                        return false;
                }
            }
        }
    }
    return true;
}
