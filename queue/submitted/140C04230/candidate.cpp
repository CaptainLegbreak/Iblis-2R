#include <atomic>

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct IMemory_140C04230;
struct MemoryTable_140C04230
{
    void* pSlot0;                           // 0x00
    void* (*pAllocate)(IMemory_140C04230*, unsigned long long, unsigned long long);   // 0x08
    void* apSlots[2];                       // 0x10
    void (*pFree)(IMemory_140C04230*, void*);   // 0x20
};
struct IMemory_140C04230 { MemoryTable_140C04230* pTable; };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40

// Names: an array of strings.
struct Array_88280
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Move(Array_88280* pOther);   // 0x0000000140079430
    void operator=(Array_88280&& t)
    {
        if (this != &t)
        {
            sub_000000014005CC40((DynArray*)this);
            Move(&t);
        }
    }
};

// One byte for each name.
struct Bytes_140C04230
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  top bit: the buffer is not owned

    explicit Bytes_140C04230(unsigned long long n)
    {
        IMemory_140C04230* const pMemory = (IMemory_140C04230*)sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140C04230*, unsigned long long, unsigned long long) = pMemory->pTable->pAllocate;
        unsigned char* const pTo = (unsigned char*)pAllocate(pMemory, n, 0x10);
        pData = pTo;
        nSize = n;
        unsigned char* const pEnd = pTo + n;
        for (unsigned char* p = pTo; p != pEnd; ++p)
            *p = 0;
        nCapacity = n & 0x7FFFFFFFFFFFFFFF;
    }
    void Reset() { pData = nullptr; nSize = 0; nCapacity = 0; }
    bool Owns() const { return !(nCapacity & 0x8000000000000000); }
    ~Bytes_140C04230()
    {
        // non-original: an empty loop (no code is left of it). The original had a loop here that was taken out, its aligned label is still there;
        // loops over the bytes that do nothing are gone too early to leave it.
        for (int nOnce = 1; nOnce < 2; ++nOnce) {}
        if (Owns())
        {
            void* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    void operator=(Bytes_140C04230&& t)
    {
        if (this != &t)
        {
            if (Owns())
            {
                void* const p = pData;
                sub_0000000140B3AC60()->Free(p);
            }
            pData = t.pData;
            nCapacity = t.nCapacity;
            nSize = t.nSize;
            t.Reset();
        }
    }
};
struct Callable_14007BF60
{
    unsigned char aStorage[0x28];           // 0x00

    Callable_14007BF60& operator=(Callable_14007BF60&& tSource);   // 0x000000014007BF60
};

struct Session_140C04230
{
    char a000000[0x508198];
    std::atomic<int> nState;                // at +0x508198
    char a50819C[0x508270 - 0x50819C];
    _RTL_SRWLOCK_STUB tLock;                // at +0x508270
    Array_88280 tNames;                     // at +0x508278
    Bytes_140C04230 tDone;                  // at +0x508290
    Callable_14007BF60 tCallback;           // at +0x5082A8
};
struct Owner_140C04230
{
    char a00[0x60];
    Session_140C04230* pSession;            // 0x60
};

// Starts a new list of names, none of them done yet, with what to call at the end; only while the state is 3.
// 0x0000000140C04230
void sub_0000000140C04230(Owner_140C04230* pThis, Array_88280&& tNames, Callable_14007BF60&& tCallback)
{
    Session_140C04230* const pSession = pThis->pSession;
    AcquireSRWLockExclusive(&pSession->tLock);
    int nExpected = 3;
    if (pSession->nState.compare_exchange_strong(nExpected, -1))
    {
        pSession->tNames = static_cast<Array_88280&&>(tNames);
        pSession->tDone = Bytes_140C04230(pSession->tNames.nSize);
        pSession->tCallback = static_cast<Callable_14007BF60&&>(tCallback);
        pSession->nState = 4;
    }
    ReleaseSRWLockExclusive(&pSession->tLock);
}
