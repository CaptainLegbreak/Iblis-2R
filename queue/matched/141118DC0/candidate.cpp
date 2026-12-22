struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct IPayload_141118DC0
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

// A callback slot: bit 0 set means it holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Callback_141118DC0
{
    unsigned long long aPayload[5];

    IPayload_141118DC0* Get()
    {
        return (*(unsigned char*)aPayload & 1) ? (IPayload_141118DC0*)(aPayload[0] & ~1ull) : (IPayload_141118DC0*)this;
    }
    ~Callback_141118DC0()
    {
        if (IPayload_141118DC0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)aPayload);
        }
    }
};

struct UIntHashNode_14008B260;
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Entry_1410ECA30
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
struct InsertResult_1410ECA30
{
    void* apIt[3];                          // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_1410ECA30 : UIntHashTable_14008B260
{
    InsertResult_1410ECA30 sub_00000001410ECA30(const Entry_1410ECA30& tEntry);   // 0x00000001410ECA30
};

struct Registry_141118DC0;

// What a registration hands back: the registry and the id to remove it by.
struct Token_141118DC0
{
    Registry_141118DC0* pRegistry;          // 0x00
    int nId;                                // 0x08
};

struct Handle_141118DC0
{
    const void* pVtbl;                      // 0x00
    Token_141118DC0 tToken;                 // 0x08
};

extern void* g_0000000141798A38[];   // 0x0000000141798A38
extern const char g_00000001417BD5B0[];   // 0x00000001417BD5B0

struct Registry_141118DC0
{
    int nNextId;                            // 0x00
    char pad04[4];
    HashSet_1410ECA30 tCallbacks;           // 0x08
    _RTL_CRITICAL_SECTION tLock;            // 0x28
};

// Registers the callback under the next id and returns a handle that names it; an empty callback gets an empty handle.
// 0x0000000141118DC0
Handle_141118DC0* sub_0000000141118DC0(Registry_141118DC0* pRegistry, Handle_141118DC0* pResult, Callback_141118DC0* pCallback)
{
    if (!pCallback->Get())
    {
        pResult->pVtbl = g_0000000141798A38;
        return pResult;
    }
    EnterCriticalSection(&pRegistry->tLock);
    int nId = pRegistry->nNextId++;
    {
        Entry_1410ECA30 tEntry;
        tEntry.nKey = nId;
        sub_000000014006B8F0(tEntry.aPayload, pCallback->aPayload);
        pRegistry->tCallbacks.sub_00000001410ECA30(tEntry);
        ((Callback_141118DC0*)tEntry.aPayload)->~Callback_141118DC0();
    }
    LeaveCriticalSection(&pRegistry->tLock);
    Token_141118DC0 tToken = { pRegistry, nId };
    pResult->tToken = tToken;
    // The vtable is stored through a volatile pointer so it stays after the token copy, as retail does (not original).
    *(const void* volatile*)&pResult->pVtbl = g_00000001417BD5B0;
    return pResult;
}
