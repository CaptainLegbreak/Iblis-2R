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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E2A0E0;   // 0x0000000141E2A0E0
extern _RTL_SRWLOCK g_0000000141E2A178;   // 0x0000000141E2A178

struct Outer_1407C9980;
Outer_1407C9980* sub_00000001407C9980(Outer_1407C9980* pObj);   // 0x00000001407C9980

struct RefCount_1407CBED0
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
struct Array_1407CBED0
{
    T* pData;
    unsigned long long nCount;
    long long nCapacity;
};

// Deletes every child (0x1407C9980) and empties the array.
inline void DeleteAll_1407CBED0(Array_1407CBED0<Outer_1407C9980*>& tArray)
{
    Outer_1407C9980** ppEnd = tArray.pData + tArray.nCount;
    for (Outer_1407C9980** pp = tArray.pData; pp != ppEnd; ++pp)
    {
        if (*pp)
            sub_00000001407C9980(*pp);
    }
    tArray.nCount = 0;
}

struct Object_1407CBED0
{
    Array_1407CBED0<char> tFirst;                   // 0x000
    char pad018[0x38 - 0x18];
    Array_1407CBED0<char> tSecond;                  // 0x038
    char pad050[0x360 - 0x50];
    Array_1407CBED0<Outer_1407C9980*> tChildren;    // 0x360
    char pad378[0x3A0 - 0x378];
    RefCount_1407CBED0* pWeakRep;                   // 0x3A0
};

// Deletes the object's children and storage, drops its weak reference, then returns it to the pool under the lock.
// 0x00000001407CBED0
void sub_00000001407CBED0(void* pUnused, Object_1407CBED0* pObject)
{
    DeleteAll_1407CBED0(pObject->tChildren);
    RefCount_1407CBED0* pRep = pObject->pWeakRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    if (pObject->tChildren.nCapacity >= 0)
    {
        void* pMemory = pObject->tChildren.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tChildren.pData = nullptr;
    }
    if (pObject->tSecond.nCapacity >= 0)
    {
        void* pMemory = pObject->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (pObject->tFirst.nCapacity >= 0)
    {
        void* pMemory = pObject->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    AcquireSRWLockExclusive(&g_0000000141E2A178);
    sub_0000000140BC8180(&g_0000000141E2A0E0, reinterpret_cast<char*>(pObject));
    ReleaseSRWLockExclusive(&g_0000000141E2A178);
}
