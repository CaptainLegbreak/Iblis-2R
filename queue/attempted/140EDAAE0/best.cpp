// the list's "not found" index
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140
extern char g_0000000141D38150[];   // 0x0000000141D38150

struct IdList_140EDAAE0
{
    unsigned int* pIds;             // 0x00
    unsigned int nCount;            // 0x08
};

// A pool of objects: dense while every slot is used, else slots are marked live in a flag array.
inline unsigned int FindId(const IdList_140EDAAE0* pIds, unsigned int nId)
{
    for (unsigned int i = 0; i < pIds->nCount; ++i)
    {
        if (pIds->pIds[i] == nId)
            return i;
    }
    return g_0000000141D38140;
}

struct Pool_140EDAAE0
{
    char pad00[0x20];
    char* pLive;                    // 0x20
    char pad28[0x4];
    unsigned int nLiveStride;       // 0x2C
    char* pData;                    // 0x30
    unsigned int nUsed;             // 0x38
    unsigned int nStride;           // 0x3C
    char pad40[0x54];
    unsigned int nCount;            // 0x94
};

// The nIndex-th object of a pool: dense while every slot is used, else counting live slots.
inline char* GetObject(const Pool_140EDAAE0* pPool, unsigned int nIndex)
{
    if (pPool->nUsed == pPool->nCount)
        return pPool->pData + nIndex * pPool->nStride;
    unsigned int nSlot = (unsigned int)-1;
    for (unsigned int nLeft = nIndex + 1; nLeft; )
    {
        ++nSlot;
        if (pPool->pLive[nSlot * pPool->nLiveStride])
            --nLeft;
    }
    return pPool->pData + nSlot * pPool->nStride;
}

struct Group_140EDAAE0
{
    char pad00[0x28];
    Pool_140EDAAE0* pPools;         // 0x28
    unsigned int nPools;            // 0x30
    char pad34[0x4];
};

struct GroupList_140EDAAE0
{
    Group_140EDAAE0* pGroups;       // 0x00
    unsigned int nCount;            // 0x08
};

// The object of id nId: its place in pIds counts through the groups' pools; in a pool that is not dense the place
// counts live slots only. The shared default when the id is not listed.
// 0x0000000140EDAAE0
char* sub_0000000140EDAAE0(unsigned int nId, const IdList_140EDAAE0* pIds, const GroupList_140EDAAE0* pGroups)
{
    unsigned int nIndex = FindId(pIds, nId);
    if (nIndex == g_0000000141D38140)
        return g_0000000141D38150;
    const Pool_140EDAAE0* pPools;
    unsigned int nPool;
    for (unsigned int nGroup = 0; nGroup < pGroups->nCount; ++nGroup)
    {
        pPools = pGroups->pGroups[nGroup].pPools;
        for (nPool = 0; nPool < pGroups->pGroups[nGroup].nPools; ++nPool)
        {
            if (nIndex < pPools[nPool].nCount)
                goto found;
            nIndex -= pPools[nPool].nCount;
        }
    }
    return g_0000000141D38150;
found:
    return GetObject(&pPools[nPool], nIndex);
}
