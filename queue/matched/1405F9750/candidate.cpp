struct Entry_1409059F0;

struct Delegate_1405F9750
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Table_1409059F0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Entry_1409059F0** ppEntries;        // 0x38
    char _unk0x40[0x10];
    Delegate_1405F9750* pBegin;         // 0x50
    Delegate_1405F9750* pEnd;           // 0x58
};

Table_1409059F0* sub_00000001405A5490(void* pRegistry);                           // 0x00000001405A5490
void sub_000000014058BEF0(Table_1409059F0* pPool, unsigned int nEntity);          // 0x000000014058BEF0

// 0x00000001405F9750
Entry_1409059F0** sub_00000001405F9750(void* pRegistry, unsigned int nEntity)
{
    Table_1409059F0* pPool = sub_00000001405A5490(pRegistry);
    sub_000000014058BEF0(pPool, nEntity);
    Delegate_1405F9750* pEnd = pPool->pEnd;
    for (Delegate_1405F9750* pIt = pPool->pBegin; pIt != pEnd; ++pIt)
    {
        pIt->pFn(pIt->pInstance, pRegistry, nEntity);
    }
    return &pPool->ppEntries[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
