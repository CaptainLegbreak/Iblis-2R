struct Instance_1405F4690
{
    char aData[0x20];
};

struct Delegate_1405F4690
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_1405F4690
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Instance_1405F4690* pInstances;     // 0x38
    char _unk0x40[0x10];
    Delegate_1405F4690* pBegin;         // 0x50
    Delegate_1405F4690* pEnd;           // 0x58
};

void sub_00000001405F6B30(Pool_1405F4690* pPool, unsigned int nEntity);   // 0x00000001405F6B30

// 0x00000001405F4690
Instance_1405F4690* sub_00000001405F4690(Pool_1405F4690* pPool, void* pRegistry, unsigned int nEntity)
{
    sub_00000001405F6B30(pPool, nEntity);
    Delegate_1405F4690* pEnd = pPool->pEnd;
    for (Delegate_1405F4690* pIt = pPool->pBegin; pIt != pEnd; ++pIt)
    {
        pIt->pFn(pIt->pInstance, pRegistry, nEntity);
    }
    return &pPool->pInstances[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
