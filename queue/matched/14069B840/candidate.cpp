void* sub_000000014066B4D0();   // 0x000000014066B4D0
int sub_000000014052CF00();   // 0x000000014052CF00

struct Field_14069B840
{
    char aData[0x20];
};

struct Component_14069B840
{
    Field_14069B840 tFirst;                 // 0x00
    Field_14069B840 tSecond;                // 0x20
    Field_14069B840 tThird;                 // 0x40
};

struct Pool_14069B840
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char aPad10[0x38 - 0x10];
    Component_14069B840* pPayload;          // 0x38
};

struct PoolData_14069B840
{
    char aPoly[0x20];                       // 0x00
    Pool_14069B840* pPool;                  // 0x20
};

struct PoolVector_14069B840
{
    PoolData_14069B840* pBegin;             // 0x00
    PoolData_14069B840* pEnd;               // 0x08
    PoolData_14069B840* pCapacity;          // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};

struct Context_14069B840
{
    char aPad00[0x68];
    PoolVector_14069B840* pPools;           // 0x68
};

// Returns one of the three 32-byte fields of the entity's component (0, 1, or anything else for the third), looked up
// in the registry's pool for that component type.
// 0x000000014069B840
Field_14069B840* sub_000000014069B840(unsigned int nEntity, int nWhich)
{
    PoolVector_14069B840* pPools = static_cast<Context_14069B840*>(sub_000000014066B4D0())->pPools;
    unsigned long long nIndex = (unsigned int)sub_000000014052CF00();
    Pool_14069B840* pPool = nIndex < pPools->size() && pPools->pBegin[nIndex].pPool ? pPools->pBegin[nIndex].pPool : nullptr;
    Component_14069B840* pComponent = &pPool->pPayload[pPool->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    switch (nWhich)
    {
    case 0:
        return &pComponent->tFirst;
    case 1:
        return &pComponent->tSecond;
    default:
        return &pComponent->tThird;
    }
}
