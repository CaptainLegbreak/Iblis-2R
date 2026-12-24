extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D3AE30;   // 0x0000000141D3AE30
extern _RTL_SRWLOCK g_0000000141D3AEC8;   // 0x0000000141D3AEC8

struct Outer_140758C40;
Outer_140758C40* sub_0000000140758C40(Outer_140758C40* pObj);   // 0x0000000140758C40

struct RefCount_14075B1E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();      // 0x18
    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};

// An array whose storage is freed only when the capacity is not negative (negative: not its own).
template <class T>
struct Array_14075B1E0
{
    T* pData;
    unsigned long long nCount;
    long long nCapacity;
};

// Deletes every child (0x140758C40) and empties the array.
inline void DeleteAll_14075B1E0(Array_14075B1E0<Outer_140758C40*>& tArray)
{
    Outer_140758C40** ppEnd = tArray.pData + tArray.nCount;
    for (Outer_140758C40** pp = tArray.pData; pp != ppEnd; ++pp)
    {
        if (*pp)
            sub_0000000140758C40(*pp);
    }
    tArray.nCount = 0;
}

struct Object_14075B1E0
{
    Array_14075B1E0<char> tFirst;                   // 0x000
    char pad018[0x38 - 0x18];
    Array_14075B1E0<char> tSecond;                  // 0x038
    char pad050[0x360 - 0x50];
    Array_14075B1E0<Outer_140758C40*> tChildren;    // 0x360
    char pad378[0x3A0 - 0x378];
    RefCount_14075B1E0* pWeakRep;                   // 0x3A0
};

// Deletes the object's children and storage, drops its weak reference, then returns it to the pool under the lock.
// 0x000000014075B1E0
void sub_000000014075B1E0(void* pUnused, Object_14075B1E0* pObject)
{
    DeleteAll_14075B1E0(pObject->tChildren);
    RefCount_14075B1E0* pRep = pObject->pWeakRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    if (pObject->tChildren.nCapacity >= 0)
    {
        void* pMemory = pObject->tChildren.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->tChildren.pData = nullptr;
    }
    if (pObject->tSecond.nCapacity >= 0)
    {
        void* pMemory = pObject->tSecond.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    if (pObject->tFirst.nCapacity >= 0)
    {
        void* pMemory = pObject->tFirst.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    AcquireSRWLockExclusive(&g_0000000141D3AEC8);
    sub_0000000140B4DDE0(&g_0000000141D3AE30, reinterpret_cast<char*>(pObject));
    ReleaseSRWLockExclusive(&g_0000000141D3AEC8);
}
