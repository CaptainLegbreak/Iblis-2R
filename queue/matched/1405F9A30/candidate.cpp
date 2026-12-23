struct Pool_1405EDB20
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;     // 0x60
};

struct sub_00000001405F9A30_Object
{
    char pad00[8];
    unsigned int nHandle;                   // 0x08
    char pad0C[0x50 - 0x0C];
    void* pEntry;                           // 0x50
};

struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
struct EntryArray_14008F610;
void sub_000000014008F610(EntryArray_14008F610* pArray, void* pKey);   // 0x000000014008F610
void* sub_00000001406DB100();   // 0x00000001406DB100
void sub_00000001405339A0(void* pPool, int nHandle);   // 0x00000001405339A0

// Removes the object's entry from the list at 0x568 of 0x14028B4C0's record, then frees its handle in the pool.
// 0x00000001405F9A30
void sub_00000001405F9A30(sub_00000001405F9A30_Object* pObject)
{
    sub_000000014008F610((EntryArray_14008F610*)(((char*)sub_000000014028B4C0()) + 0x568), pObject->pEntry);
    Pool_1405EDB20* pPool = (Pool_1405EDB20*)sub_00000001406DB100();
    unsigned int nHandle = pObject->nHandle;
    sub_00000001405339A0(pPool, nHandle);
    unsigned int nIndex = nHandle & 0xFFFFF;
    pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
    pPool->nFree = nIndex;
}
