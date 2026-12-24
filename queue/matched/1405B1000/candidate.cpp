struct Entry_1405B1000
{
    char aUnk00[0xB0];
    void* pResource;                        // 0xB0
    char aUnkB8[0xC0 - 0xB8];
};

struct Pool_1405BB500
{
    void* pUnk00;
    unsigned int** ppPages;                 // 0x08
    char aUnk10[0x38 - 0x10];
    Entry_1405B1000* pEntries;              // 0x38
};

struct Registry_1405BB500
{
    Pool_1405BB500& Assure();   // 0x00000001405BB500
};
void Release();   // 0x00000001405D3C30
// iblis: differs releases the resource passed to it

// 0x00000001405B1000
void sub_00000001405B1000(void* pThis, unsigned int nHandle)
{
    Pool_1405BB500* pTable = (&((Registry_1405BB500*)pThis)->Assure());
    Entry_1405B1000* pEntry = &pTable->pEntries[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    if (pEntry->pResource)
    {
        reinterpret_cast<void (*)(void*)>(Release)(pEntry->pResource);
    }
    pEntry->pResource = nullptr;
}
