void* sub_00000001406DB100();   // 0x00000001406DB100
int sub_000000014059B830();   // 0x000000014059B830

struct Field_14070B510
{
    char aData[0x20];
};

struct Component_14070B510
{
    Field_14070B510 tFirst;                 // 0x00
    Field_14070B510 tSecond;                // 0x20
    Field_14070B510 tThird;                 // 0x40
};

struct Pool_14070B510
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char aPad10[0x38 - 0x10];
    Component_14070B510* pPayload;          // 0x38
};

struct PoolData_14070B510
{
    char aPoly[0x20];                       // 0x00
    Pool_14070B510* pPool;                  // 0x20
};

struct PoolVector_14070B510
{
    PoolData_14070B510* pBegin;             // 0x00
    PoolData_14070B510* pEnd;               // 0x08
    PoolData_14070B510* pCapacity;          // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};

struct Context_14070B510
{
    char aPad00[0x68];
    PoolVector_14070B510* pPools;           // 0x68
};

// Returns one of the three 32-byte fields of the entity's component (0, 1, or anything else for the third), looked up
// in the registry's pool for that component type.
// 0x000000014070B510
Field_14070B510* sub_000000014070B510(unsigned int nEntity, int nWhich)
{
    PoolVector_14070B510* pPools = static_cast<Context_14070B510*>(sub_00000001406DB100())->pPools;
    unsigned long long nIndex = (unsigned int)sub_000000014059B830();
    Pool_14070B510* pPool = nIndex < pPools->size() && pPools->pBegin[nIndex].pPool ? pPools->pBegin[nIndex].pPool : nullptr;
    Component_14070B510* pComponent = &pPool->pPayload[pPool->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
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
