struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Object_140352DE0
{
    char aUnknown00[0x58];
    void* pData;                                // 0x58
    unsigned long long nSize;                   // 0x60
    long long nCapacity;                        // 0x68
    char aUnknown70[0x170 - 0x70];
    Tagged14005F1C0 tCallback;        // 0x170
};

// Destroys the object's callback and array storage, then returns the object to the pool allocator.
// 0x0000000140352DE0
void sub_0000000140352DE0(void* pUnused, Object_140352DE0* pObject)
{
    if (!pObject)
        return;
    sub_0000000140064930_Object* pCallback;
    if (pObject->tCallback.bHeap)
        pCallback = (sub_0000000140064930_Object*)(pObject->tCallback.nValue & ~1ull);
    else
        pCallback = (sub_0000000140064930_Object*)&pObject->tCallback;
    if (pCallback)
    {
        pCallback->Destroy(0);
        sub_000000014005EF70(&pObject->tCallback);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = 0;
    }
    reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pObject);
}
