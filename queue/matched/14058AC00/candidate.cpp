struct Pool_14057EDC0
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    char pad38[0x60 - 0x38];
    unsigned int nFree;     // 0x60
};

struct sub_000000014058AC00_Object
{
    char pad00[8];
    unsigned int nHandle;                   // 0x08
    char pad0C[0x50 - 0x0C];
    void* pEntry;                           // 0x50
};

struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
struct EntryArray_14007FCD0;
void sub_000000014007FCD0(EntryArray_14007FCD0* pArray, void* pKey);   // 0x000000014007FCD0
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001404C5100(void* pPool, int nHandle);   // 0x00000001404C5100

// Removes the object's entry from the list at 0x568 of 0x140244490's record, then frees its handle in the pool.
// 0x000000014058AC00
void sub_000000014058AC00(sub_000000014058AC00_Object* pObject)
{
    sub_000000014007FCD0((EntryArray_14007FCD0*)(((char*)sub_0000000140244490()) + 0x568), pObject->pEntry);
    Pool_14057EDC0* pPool = (Pool_14057EDC0*)sub_000000014066B4D0();
    unsigned int nHandle = pObject->nHandle;
    sub_00000001404C5100(pPool, nHandle);
    unsigned int nIndex = nHandle & 0xFFFFF;
    pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
    pPool->nFree = nIndex;
}
