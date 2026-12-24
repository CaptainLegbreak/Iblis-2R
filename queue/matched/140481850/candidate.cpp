extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

class RefCount_140481850
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Object_140481850
{
    char _unk0x000[0x168];
    SharedObject* pShared;          // 0x168
    char _unk0x170[0x1D0 - 0x170];
    void* pFirstData;               // 0x1D0
    unsigned long long nFirstCount; // 0x1D8
    long long nFirstCapacity;       // 0x1E0, negative: storage not owned
    char _unk0x1E8[0x230 - 0x1E8];
    void* pSecondData;              // 0x230
    unsigned long long nSecondCount;// 0x238
    long long nSecondCapacity;      // 0x240, negative: storage not owned
    char _unk0x248[0x2D8 - 0x248];
    void* pObject;                  // 0x2D8
    RefCount_140481850* pRefCount;  // 0x2E0
};

void sub_00000001405FEA90(char* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object

// Deleting destructor (object size 0x2E8): releases the shared pointer at +0x2D8, frees the two owned buffers,
// drops the pooled shared object at +0x168, runs the base destructor, then frees the object if asked.
// 0x0000000140481850
Object_140481850* sub_0000000140481850(Object_140481850* pThis, unsigned int nFlags)
{
    RefCount_140481850* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        if (_InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
    if (pThis->nSecondCapacity >= 0)
    {
        void* pMemory = pThis->pSecondData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    if (pThis->nFirstCapacity >= 0)
    {
        void* pMemory = pThis->pFirstData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    SharedObject* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_0000000140750C80()->tAllocator.Free(pShared);
    }
    sub_00000001405FEA90(reinterpret_cast<char*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x2E8);
    }
    return pThis;
}
