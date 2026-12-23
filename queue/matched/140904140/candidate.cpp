struct Entry_140904140
{
    void* pData;            // 0x00
    char pad8[0x88 - 0x8];
};

struct Pool_14053B080
{
    char pad0[0x8];
    unsigned int** ppPages; // 0x08
    char pad10[0x38 - 0x10];
    Entry_140904140* pEntries;  // 0x38
};

struct Registry_14053B080
{
    Pool_14053B080& Assure();   // 0x000000014053B080
};
void* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the object handed to the next call
struct Owner_14087BF90;
struct Item_14087BF90;
void sub_000000014087BF90(Owner_14087BF90* pOwner, Item_14087BF90* pItem);   // 0x000000014087BF90

// 0x0000000140904140
void sub_0000000140904140(void* pContext, unsigned int nId)
{
    Pool_14053B080* pRegistry = (&((Registry_14053B080*)pContext)->Assure());
    Entry_140904140* pEntry = &pRegistry->pEntries[pRegistry->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_000000014087BF90((Owner_14087BF90*)(sub_000000014085BA30()), (Item_14087BF90*)pEntry->pData);
}
