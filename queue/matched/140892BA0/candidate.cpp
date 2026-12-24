struct Entry_140892BA0
{
    void* pData;            // 0x00
    char pad8[0x88 - 0x8];
};

struct Pool_1404CC7E0
{
    char pad0[0x8];
    unsigned int** ppPages; // 0x08
    char pad10[0x38 - 0x10];
    Entry_140892BA0* pEntries;  // 0x38
};

struct Registry_1404CC7E0
{
    Pool_1404CC7E0& Assure();   // 0x00000001404CC7E0
};
void* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the object handed to the next call
struct Owner_14080AD80;
struct Item_14080AD80;
void sub_000000014080AD80(Owner_14080AD80* pOwner, Item_14080AD80* pItem);   // 0x000000014080AD80

// 0x0000000140892BA0
void sub_0000000140892BA0(void* pContext, unsigned int nId)
{
    Pool_1404CC7E0* pRegistry = (&((Registry_1404CC7E0*)pContext)->Assure());
    Entry_140892BA0* pEntry = &pRegistry->pEntries[pRegistry->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_000000014080AD80((Owner_14080AD80*)(sub_00000001407EA880()), (Item_14080AD80*)pEntry->pData);
}
