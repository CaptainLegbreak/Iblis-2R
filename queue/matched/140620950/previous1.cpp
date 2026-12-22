struct Entry_140620950
{
    char aUnk00[0xB0];
    void* pResource;                        // 0xB0
    char aUnkB8[0xC0 - 0xB8];
};

struct Table_140620950
{
    void* pUnk00;
    unsigned int** ppPages;                 // 0x08
    char aUnk10[0x38 - 0x10];
    Entry_140620950* pEntries;              // 0x38
};

Table_140620950* sub_000000014062AE70(void* pThis);   // 0x000000014062AE70
void sub_00000001406435A0();   // 0x00000001406435A0
// iblis: differs releases the resource passed to it

// 0x0000000140620950
void sub_0000000140620950(void* pThis, unsigned int nHandle)
{
    Table_140620950* pTable = sub_000000014062AE70(pThis);
    Entry_140620950* pEntry = &pTable->pEntries[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    if (pEntry->pResource)
    {
        reinterpret_cast<void (*)(void*)>(sub_00000001406435A0)(pEntry->pResource);
    }
    pEntry->pResource = nullptr;
}
