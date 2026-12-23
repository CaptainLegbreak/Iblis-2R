struct Entry_1409055A0
{
    char pad0[0x20];
    void* pData;            // 0x20
    char pad28[0x68 - 0x28];
};

struct Pool_1405A5AC0
{
    char pad0[0x8];
    unsigned int** ppPages; // 0x08
    char pad10[0x38 - 0x10];
    Entry_1409055A0* pEntries;  // 0x38
};

struct World_1409055A0
{
    char pad0[0x25F78];
    char tQueue[0x8];       // 0x25F78
};

struct Registry_1405A5AC0
{
    Pool_1405A5AC0& Assure();   // 0x00000001405A5AC0
};
World_1409055A0* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the object handed to the next call
void sub_00000001408D62C0(void* pQueue, void* pData);   // 0x00000001408D62C0

// 0x00000001409055A0
void sub_00000001409055A0(void* pContext, unsigned int nId)
{
    Pool_1405A5AC0* pRegistry = (&((Registry_1405A5AC0*)pContext)->Assure());
    Entry_1409055A0* pEntry = &pRegistry->pEntries[pRegistry->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_00000001408D62C0(sub_000000014085BA30()->tQueue, pEntry->pData);
}
