struct Pool_1405EDB20
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    unsigned int* pSlotsEnd;   // 0x38
    char pad40[0x60 - 0x40];
    unsigned int nFree;     // 0x60
};

struct sub_0000000140927E10_Object
{
    char pad00[0x18];
    unsigned int nHandle;                   // 0x18
};

void* sub_00000001406DB100();   // 0x00000001406DB100
void sub_00000001405339A0(void* pPool, int nHandle);   // 0x00000001405339A0

// Frees the object's handle in the pool if the handle is still live (in range and its slot still holds it).
// 0x0000000140927E10
void sub_0000000140927E10(void* pThis, sub_0000000140927E10_Object* pObject)
{
    Pool_1405EDB20* pPool = (Pool_1405EDB20*)sub_00000001406DB100();
    unsigned int nHandle = pObject->nHandle;
    unsigned long long nSlot = nHandle & 0xFFFFF;
    [&]() -> void
    {
        if (nSlot < (unsigned long long)(pPool->pSlotsEnd - pPool->pSlots) && pPool->pSlots[nSlot] == nHandle)
        {
            sub_00000001405339A0(pPool, nHandle);
            unsigned int nIndex = nHandle & 0xFFFFF;
            pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
            pPool->nFree = nIndex;
        }
    }();
}
