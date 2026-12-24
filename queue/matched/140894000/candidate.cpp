struct Entry_140894000
{
    char pad0[0x20];
    void* pData;            // 0x20
    char pad28[0x68 - 0x28];
};

struct Pool_140537190
{
    char pad0[0x8];
    unsigned int** ppPages; // 0x08
    char pad10[0x38 - 0x10];
    Entry_140894000* pEntries;  // 0x38
};

struct World_140894000
{
    char pad0[0x25F78];
    char tQueue[0x8];       // 0x25F78
};

struct Registry_140537190
{
    Pool_140537190& Assure();   // 0x0000000140537190
};
World_140894000* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the object handed to the next call
void sub_0000000140864DC0(void* pQueue, void* pData);   // 0x0000000140864DC0

// 0x0000000140894000
void sub_0000000140894000(void* pContext, unsigned int nId)
{
    Pool_140537190* pRegistry = (&((Registry_140537190*)pContext)->Assure());
    Entry_140894000* pEntry = &pRegistry->pEntries[pRegistry->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_0000000140864DC0(sub_00000001407EA880()->tQueue, pEntry->pData);
}
