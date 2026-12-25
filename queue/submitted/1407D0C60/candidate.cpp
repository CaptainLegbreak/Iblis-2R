// Walks a component pool from its end and drops every object that no longer passes its update.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_1407D0C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct Object_1405D4A50
{
    char aUnknown000[0x2C8];
    int n2C8;                               // 0x2C8
};
struct Handle_1407D0C60
{
    Object_1405D4A50* pObject;              // 0x00
    RefCount_1407D0C60* pControl;           // 0x08

    Handle_1407D0C60() : pObject(nullptr), pControl(nullptr) {}
    Handle_1407D0C60(Object_1405D4A50* p, RefCount_1407D0C60* c) : pObject(p), pControl(c) {}
    ~Handle_1407D0C60() { Release(pControl); }
    __forceinline static void Release(RefCount_1407D0C60* pRep)
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
    __forceinline void Reset()
    {
        RefCount_1407D0C60* pRep = pControl;
        pObject = nullptr;
        pControl = nullptr;
        Release(pRep);
    }
};
struct Component_1407D0C60
{
    char aUnknown00[0xB8];
    Handle_1407D0C60 tHandle;               // 0xB8
    char aUnknownC8[8];
};
struct Pool_140525150
{
    char aUnknown00[0x20];
    unsigned int* pPackedBegin;             // 0x20
    unsigned int* pPackedEnd;               // 0x28
    void* pUnknown30;                       // 0x30
    Component_1407D0C60* pComponents;       // 0x38

    unsigned long long size() const { return pPackedEnd - pPackedBegin; }
};
struct Registry_140525150
{
    Pool_140525150& Assure();   // 0x0000000140525150
};
struct Registry_1405A66C0;
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001405D4A50(Object_1405D4A50* self);   // 0x00000001405D4A50
bool sub_00000001405D41D0(Object_1405D4A50* pObject, Registry_140525150* pRegistry, int nArg);   // 0x00000001405D41D0

// 0x00000001407D0C60
void sub_00000001407D0C60()
{
    sub_00000001405A66C0();
    Registry_140525150* pRegistry = (Registry_140525150*)sub_000000014066B4D0();
    Pool_140525150* pPool = &pRegistry->Assure();
    if (pPool)
    {
        for (unsigned long long n = pPool->size(); n; --n)
        {
            Component_1407D0C60& tComponent = pPool->pComponents[n - 1];
            Object_1405D4A50* pObject = tComponent.tHandle.pObject;
            if (pObject)
            {
                sub_00000001405D4A50(pObject);
                if (!sub_00000001405D41D0(pObject, pRegistry, pObject->n2C8))
                    tComponent.tHandle.Reset();
            }
        }
    }
}
