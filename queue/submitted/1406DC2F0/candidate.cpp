// EnTT registry clear: removes every entity from each pool (last pool first), then releases every live entity into
// the free list (bumping its version), walking the entity list from the end.
struct Registry_1406DC2F0;

struct Pool_1406DC2F0
{
    char unk0x00[0x20];
    unsigned int* pPackedBegin;             // 0x20
    unsigned int* pPackedEnd;               // 0x28
};

struct PoolData_1406DC2F0;
struct PoolOps_1406DC2F0
{
    void (*pfRemove)(PoolData_1406DC2F0* pData, Registry_1406DC2F0* pRegistry, const unsigned int* pFirst, const unsigned int* pLast);
};

struct PoolData_1406DC2F0
{
    char unk0x00[0x18];
    const PoolOps_1406DC2F0* pOps;          // 0x18
    Pool_1406DC2F0* pPool;                  // 0x20

    void Remove(Registry_1406DC2F0* pRegistry, const unsigned int* pFirst, const unsigned int* pLast)
    {
        const unsigned int* const& rLast = pLast;
        pOps->pfRemove(this, pRegistry, pFirst, rLast);
    }
};

struct Registry_1406DC2F0
{
    PoolData_1406DC2F0* pPoolsBegin;        // 0x00
    PoolData_1406DC2F0* pPoolsEnd;          // 0x08
    char unk0x10[0x30 - 0x10];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38
    char unk0x40[0x60 - 0x40];
    unsigned int nFreeHead;                 // 0x60

    void Clear();
};

// 0x00000001406DC2F0
void Registry_1406DC2F0::Clear()
{
    for (long long nPos = pPoolsEnd - pPoolsBegin; nPos; --nPos)
    {
        PoolData_1406DC2F0& tData = pPoolsBegin[nPos - 1];
        if (Pool_1406DC2F0* pPool = tData.pPool)
        {
            const unsigned int* pFirst = pPool->pPackedBegin;
            const unsigned int* pLast = pFirst + (pPool->pPackedEnd - pFirst);
            tData.Remove(this, pFirst, pLast);
        }
    }
    for (long long nPos = pEntitiesEnd - pEntitiesBegin; nPos; --nPos)
    {
        unsigned int nEntity = pEntitiesBegin[nPos - 1];
        if ((nEntity & 0xFFFFF) == (unsigned long long)(nPos - 1))
        {
            unsigned int nIndex = nEntity & 0xFFFFF;
            pEntitiesBegin[nIndex] = ((nEntity & 0xFFF00000) + 0x100000) | nFreeHead;
            nFreeHead = nIndex;
        }
    }
}
