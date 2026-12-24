struct Entry_1408943E0;

struct Delegate_14058A920
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Table_1408943E0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Entry_1408943E0** ppEntries;        // 0x38
    char _unk0x40[0x10];
    Delegate_14058A920* pBegin;         // 0x50
    Delegate_14058A920* pEnd;           // 0x58
};

Table_1408943E0* Assure(void* pRegistry);                           // 0x0000000140536B60
void** sub_000000014051D520(Table_1408943E0* pPool, unsigned int nEntity);   // 0x000000014051D520

// 0x000000014058A920
Entry_1408943E0** sub_000000014058A920(void* pRegistry, unsigned int nEntity)
{
    Table_1408943E0* pPool = Assure(pRegistry);
    sub_000000014051D520(pPool, nEntity);
    Delegate_14058A920* pEnd = pPool->pEnd;
    for (Delegate_14058A920* pIt = pPool->pBegin; pIt != pEnd; ++pIt)
    {
        pIt->pFn(pIt->pInstance, pRegistry, nEntity);
    }
    return &pPool->ppEntries[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
