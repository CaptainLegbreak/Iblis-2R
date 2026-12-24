struct Instance_140585870
{
    char aData[0x20];
};

struct Delegate_140585870
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_140585870
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Instance_140585870* pInstances;     // 0x38
    char _unk0x40[0x10];
    Delegate_140585870* pBegin;         // 0x50
    Delegate_140585870* pEnd;           // 0x58
};

void sub_0000000140587C90(Pool_140585870* pPool, unsigned int nEntity);   // 0x0000000140587C90

// 0x0000000140585870
Instance_140585870* sub_0000000140585870(Pool_140585870* pPool, void* pRegistry, unsigned int nEntity)
{
    sub_0000000140587C90(pPool, nEntity);
    Delegate_140585870* pEnd = pPool->pEnd;
    for (Delegate_140585870* pIt = pPool->pBegin; pIt != pEnd; ++pIt)
    {
        pIt->pFn(pIt->pInstance, pRegistry, nEntity);
    }
    return &pPool->pInstances[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
