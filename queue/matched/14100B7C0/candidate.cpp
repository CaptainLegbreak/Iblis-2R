extern int g_0000000141D38140;   // 0x0000000141D38140

// A handle to a block of the pool: below 0x10000 an entry of its table, from 0x10000 on an offset into its
// linear area.
struct Handle_14100B7C0
{
    unsigned int nId;
};

struct PoolEntry_14100B7C0
{
    int nRefs;                              // 0x00
    char* pData;                            // 0x08
};

struct Pool_14100B7C0
{
    PoolEntry_14100B7C0* pEntries;          // 0x00
    char unk0x08[0x18];
    char* pLinear;                          // 0x20

    Handle_14100B7C0 Allocate(unsigned int nSize);   // 0x0000000140FBD1F0

    __forceinline char* GetData(Handle_14100B7C0 tHandle) const
    {
        if (tHandle.nId >= 0x10000)
            return pLinear + (tHandle.nId - 0x10000);
        return pEntries[tHandle.nId].pData;
    }
    __forceinline void AddRef(Handle_14100B7C0 tHandle)
    {
        if (tHandle.nId < 0x10000)
            ++pEntries[tHandle.nId].nRefs;
    }
};

// What a buffer view describes: its data, element count, stride and format.
struct Layout_14100B7C0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFormat;                   // 0x10
};

struct Buffer_14100B7C0
{
    Pool_14100B7C0* pPool;                  // 0x00
    Layout_14100B7C0 tLayout;               // 0x08
    Handle_14100B7C0 tHandle;               // 0x20
};

// Allocates nCount 64-byte elements from the pool and describes them in pBuffer; false when the pool is full.
// 0x000000014100B7C0
bool sub_000000014100B7C0(Pool_14100B7C0* pPool, Buffer_14100B7C0* pBuffer, unsigned int nCount)
{
    Handle_14100B7C0 tHandle = pPool->Allocate(nCount * 64);
    if (tHandle.nId == (unsigned int)g_0000000141D38140)
        return false;
    Layout_14100B7C0 tLayout;
    tLayout.pData = pPool->GetData(tHandle);
    tLayout.nCount = nCount;
    tLayout.nStride = 0x40;
    tLayout.nFormat = 0xFFFFFFFF;
    pBuffer->tHandle = tHandle;
    pBuffer->pPool = pPool;
    pBuffer->tLayout = tLayout;
    pPool->AddRef(tHandle);
    return true;
}
