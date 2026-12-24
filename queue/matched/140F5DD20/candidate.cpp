extern int g_0000000141C48F60;   // 0x0000000141C48F60

// A handle to a block of the pool: below 0x10000 an entry of its table, from 0x10000 on an offset into its
// linear area.
struct Handle_140F5DD20
{
    unsigned int nId;
};

struct PoolEntry_140F5DD20
{
    int nRefs;                              // 0x00
    char* pData;                            // 0x08
};

struct Pool_140F5DD20
{
    PoolEntry_140F5DD20* pEntries;          // 0x00
    char unk0x08[0x18];
    char* pLinear;                          // 0x20

    Handle_140F5DD20 Allocate(unsigned int nSize);   // 0x0000000140F38F20

    __forceinline char* GetData(Handle_140F5DD20 tHandle) const
    {
        if (tHandle.nId >= 0x10000)
            return pLinear + (tHandle.nId - 0x10000);
        return pEntries[tHandle.nId].pData;
    }
    __forceinline void AddRef(Handle_140F5DD20 tHandle)
    {
        if (tHandle.nId < 0x10000)
            ++pEntries[tHandle.nId].nRefs;
    }
};

// What a buffer view describes: its data, element count, stride and format.
struct Layout_140F5DD20
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFormat;                   // 0x10
};

struct Buffer_140F5DD20
{
    Pool_140F5DD20* pPool;                  // 0x00
    Layout_140F5DD20 tLayout;               // 0x08
    Handle_140F5DD20 tHandle;               // 0x20
};

// Allocates nCount 12-byte elements from the pool and describes them in pBuffer; false when the pool is full.
// 0x0000000140F5DD20
bool sub_0000000140F5DD20(Pool_140F5DD20* pPool, Buffer_140F5DD20* pBuffer, unsigned int nCount)
{
    Handle_140F5DD20 tHandle = pPool->Allocate(nCount * 12);
    if (tHandle.nId == (unsigned int)g_0000000141C48F60)
        return false;
    Layout_140F5DD20 tLayout;
    tLayout.pData = pPool->GetData(tHandle);
    tLayout.nCount = nCount;
    tLayout.nStride = 0xC;
    tLayout.nFormat = 0x21;
    pBuffer->tHandle = tHandle;
    pBuffer->pPool = pPool;
    pBuffer->tLayout = tLayout;
    pPool->AddRef(tHandle);
    return true;
}
