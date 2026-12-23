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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

class RefCount_1404CDC00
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

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Object_1404CDC00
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
    RefCount_1404CDC00* pRefCount;  // 0x2E0
};

void sub_000000014066E3D0(char* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object

// Deleting destructor (object size 0x2E8): releases the shared pointer at +0x2D8, frees the two owned buffers,
// drops the pooled shared object at +0x168, runs the base destructor, then frees the object if asked.
// 0x00000001404CDC00
Object_1404CDC00* sub_00000001404CDC00(Object_1404CDC00* pThis, unsigned int nFlags)
{
    RefCount_1404CDC00* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        if (_InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
    if (pThis->nSecondCapacity >= 0)
    {
        void* pMemory = pThis->pSecondData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (pThis->nFirstCapacity >= 0)
    {
        void* pMemory = pThis->pFirstData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    SharedObject* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_00000001407C14D0()->tAllocator.Free(pShared);
    }
    sub_000000014066E3D0(reinterpret_cast<char*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x2E8);
    }
    return pThis;
}
