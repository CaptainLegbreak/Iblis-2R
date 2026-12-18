struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_000000014021BA70(void* pObject);   // 0x000000014021BA70

// 0x00000001400F3460
void sub_00000001400F3460(void* pObject)
{
    sub_000000014021BA70(pObject);
    DamageAllocator* pAllocator = FOG_GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, pObject);
}
