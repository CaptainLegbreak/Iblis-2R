struct Pool_14057EDC0
{
    char pad0[0x30];
    unsigned int* pSlots;   // 0x30
    unsigned int* pSlotsEnd;   // 0x38
    char pad40[0x60 - 0x40];
    unsigned int nFree;     // 0x60
};

struct sub_00000001408B6840_Object
{
    char pad00[0x18];
    unsigned int nHandle;                   // 0x18
};

void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001404C5100(void* pPool, int nHandle);   // 0x00000001404C5100

// Frees the object's handle in the pool if the handle is still live (in range and its slot still holds it).
// 0x00000001408B6840
void sub_00000001408B6840(void* pThis, sub_00000001408B6840_Object* pObject)
{
    Pool_14057EDC0* pPool = (Pool_14057EDC0*)sub_000000014066B4D0();
    unsigned int nHandle = pObject->nHandle;
    unsigned long long nSlot = nHandle & 0xFFFFF;
    [&]() -> void
    {
        if (nSlot < (unsigned long long)(pPool->pSlotsEnd - pPool->pSlots) && pPool->pSlots[nSlot] == nHandle)
        {
            sub_00000001404C5100(pPool, nHandle);
            unsigned int nIndex = nHandle & 0xFFFFF;
            pPool->pSlots[nIndex] = ((nHandle & 0xFFF00000) + 0x100000) | pPool->nFree;
            pPool->nFree = nIndex;
        }
    }();
}
