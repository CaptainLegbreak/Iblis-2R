#include <intrin.h>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_14005CC40;
struct Array_14005CC40
{
    Entry_14005CC40* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct RefCount_14147A7F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct IUnknown_14147A7F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

// A buffer whose storage is freed through the process allocator when it owns it (capacity not negative).
struct Buffer_14147A7F0
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

extern const char g_0000000141733348[];   // 0x0000000141733348
extern const char g_000000014162BF30[];   // 0x000000014162BF30

// The flags are volatile so each is read with its own load and cleared with its own store, as retail does (not original).
struct Device_14147A7F0
{
    const void* pVtbl;                      // 0x00
    char pad08[8];
    RefCount_14147A7F0* pRep;               // 0x10, weak reference
    IUnknown_14147A7F0* pFirst;             // 0x18
    IUnknown_14147A7F0* pSecond;            // 0x20
    volatile bool bComInit;                          // 0x28
    volatile bool bComInitOk;                        // 0x29
    volatile bool bOwnsSecond;                       // 0x2A
    volatile bool bOwnsFirst;                        // 0x2B
    volatile bool bRunning;                          // 0x2C
    char pad2D[3];
    Buffer_14147A7F0 tFirstBuffer;          // 0x30
    char pad48[0x10];
    _RTL_SRWLOCK tLock;                     // 0x58
    Buffer_14147A7F0 tSecondBuffer;         // 0x60
    char pad78[0x10];
    Array_14005CC40 tEntries;               // 0x88
};

// Destructor: under the lock, releases the two interfaces it owns and undoes COM initialisation, then frees its
// entries and buffers, releases both interfaces, drops the weak reference and sets the base vtable.
// 0x000000014147A7F0
void sub_000000014147A7F0(Device_14147A7F0* pDevice)
{
    pDevice->pVtbl = g_0000000141733348;
    AcquireSRWLockExclusive(&pDevice->tLock);
    if (pDevice->bOwnsSecond)
    {
        IUnknown_14147A7F0* p = pDevice->pSecond;
        if (p)
        {
            pDevice->pSecond = nullptr;
            p->Release();
        }
        pDevice->bOwnsSecond = false;
    }
    if (pDevice->bOwnsFirst)
    {
        IUnknown_14147A7F0* p = pDevice->pFirst;
        if (p)
        {
            pDevice->pFirst = nullptr;
            p->Release();
        }
        pDevice->bOwnsFirst = false;
    }
    if (pDevice->bComInit)
    {
        if (pDevice->bComInitOk)
            CoUninitialize();
        pDevice->bComInit = false;
        pDevice->bComInitOk = false;
    }
    pDevice->bRunning = false;
    ReleaseSRWLockExclusive(&pDevice->tLock);

    sub_000000014005CC40(&pDevice->tEntries);
    if (pDevice->tSecondBuffer.nCapacity >= 0)
    {
        void* p = pDevice->tSecondBuffer.pData;
        sub_0000000140B3AC60()->Free(p);
    }
    if (pDevice->tFirstBuffer.nCapacity >= 0)
    {
        void* p = pDevice->tFirstBuffer.pData;
        sub_0000000140B3AC60()->Free(p);
    }
    if (pDevice->pSecond)
        pDevice->pSecond->Release();
    if (pDevice->pFirst)
        pDevice->pFirst->Release();
    RefCount_14147A7F0* pRep = pDevice->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    pDevice->pVtbl = g_000000014162BF30;
}
