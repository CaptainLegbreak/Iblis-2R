struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_140951010;
void sub_0000000140951010(Object_140951010* pObject);   // 0x0000000140951010

struct Owner_140953100;
void sub_0000000140953100(Owner_140953100* pOwner);   // 0x0000000140953100
struct D2GlobalStateStrc;
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30

struct Element_1400959F0 { unsigned long long a; };
struct Array_1400959F0 { Element_1400959F0* pData; unsigned long long nCount; unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };
void sub_00000001400959F0(Array_1400959F0* pThis, unsigned long long nRequired);   // 0x00000001400959F0

// An array of object pointers: 63-bit capacity, top bit set while the storage is not the array's own.
struct ObjectArray_1409058C0
{
    Object_140951010** ppObjects;           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // push_back of a reference that may point into the array itself.
    void PushBack(Object_140951010* const& pObject)
    {
        unsigned long long nIndex = (reinterpret_cast<long long>(&pObject) - reinterpret_cast<long long>(ppObjects)) >> 3;
        if (nCount == nCapacity)
            sub_00000001400959F0(reinterpret_cast<Array_1400959F0*>(this), nCapacity + 1);
        Object_140951010** ppDest = ppObjects + nCount;
        if (nIndex < nCount)
            *ppDest = ppObjects[nIndex];
        else
            *ppDest = pObject;
        ++nCount;
    }
};

// Objects waiting to be deleted, behind a lock.
struct Graveyard_1409058C0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    ObjectArray_1409058C0 tObjects;         // 0x08

    void Add(Object_140951010* pObject)
    {
        AcquireSRWLockExclusive(&tLock);
        tObjects.PushBack(pObject);
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Config_1409A0670
{
    char pad00000[0x64];
    bool bDeferDelete;                      // 0x64
    char pad00065[0x32240 - 0x65];
    Graveyard_1409058C0 tGraveyard;         // 0x32240
};

extern Config_1409A0670* g_00000001419ADDE0;   // 0x00000001419ADDE0
// iblis: differs read here as the typed config (as 1409A0670 does); other units keep it void*

// An owning pointer to an object.
struct Handle_1409058C0
{
    Object_140951010* pObject;
};

// Detaches the object, then deletes it now or, when deletion is deferred, puts it in the graveyard; clears the handle.
// 0x00000001409058C0
void sub_00000001409058C0(Handle_1409058C0* pHandle)
{
    sub_0000000140953100(reinterpret_cast<Owner_140953100*>(pHandle->pObject));
    sub_000000014085BA30();
    Object_140951010* pObject = pHandle->pObject;
    if (pObject)
    {
        Config_1409A0670* pConfig = g_00000001419ADDE0;
        if (pConfig->bDeferDelete)
        {
            Object_140951010* pDead = pObject;
            AcquireSRWLockExclusive(&pConfig->tGraveyard.tLock);
            pConfig->tGraveyard.tObjects.PushBack(pDead);
            ReleaseSRWLockExclusive(&pConfig->tGraveyard.tLock);
        }
        else
        {
            sub_0000000140951010(pObject);
            GetAllocator()->Free(pObject);
        }
    }
    pHandle->pObject = nullptr;
}
