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

struct IPayload_1410945D0
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

// A callback slot: bit 0 set means it holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Callback_1410945D0
{
    unsigned long long aPayload[5];

    IPayload_1410945D0* Get()
    {
        return (*(unsigned char*)aPayload & 1) ? (IPayload_1410945D0*)(aPayload[0] & ~1ull) : (IPayload_1410945D0*)this;
    }
    ~Callback_1410945D0()
    {
        if (IPayload_1410945D0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)aPayload);
        }
    }
};

struct UIntHashNode_14007C1C0;
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Entry_141068750
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
struct InsertResult_141068750
{
    void* apIt[3];                          // 0x00
    bool bInserted;                         // 0x18
};
struct HashSet_141068750 : UIntHashTable_14007C1C0
{
    InsertResult_141068750 sub_0000000141068750(const Entry_141068750& tEntry);   // 0x0000000141068750
};

struct Registry_1410945D0;

// What a registration hands back: the registry and the id to remove it by.
struct Token_1410945D0
{
    Registry_1410945D0* pRegistry;          // 0x00
    int nId;                                // 0x08
};

struct Handle_1410945D0
{
    const void* pVtbl;                      // 0x00
    Token_1410945D0 tToken;                 // 0x08
};

extern void* g_00000001416AB3C8[];   // 0x00000001416AB3C8
extern const char g_00000001416CFFD0[];   // 0x00000001416CFFD0

struct Registry_1410945D0
{
    int nNextId;                            // 0x00
    char pad04[4];
    HashSet_141068750 tCallbacks;           // 0x08
    _RTL_CRITICAL_SECTION tLock;            // 0x28
};

// Registers the callback under the next id and returns a handle that names it; an empty callback gets an empty handle.
// 0x00000001410945D0
Handle_1410945D0* sub_00000001410945D0(Registry_1410945D0* pRegistry, Handle_1410945D0* pResult, Callback_1410945D0* pCallback)
{
    if (!pCallback->Get())
    {
        pResult->pVtbl = g_00000001416AB3C8;
        return pResult;
    }
    EnterCriticalSection(&pRegistry->tLock);
    int nId = pRegistry->nNextId++;
    {
        Entry_141068750 tEntry;
        tEntry.nKey = nId;
        sub_00000001400660D0(tEntry.aPayload, pCallback->aPayload);
        pRegistry->tCallbacks.sub_0000000141068750(tEntry);
        ((Callback_1410945D0*)tEntry.aPayload)->~Callback_1410945D0();
    }
    LeaveCriticalSection(&pRegistry->tLock);
    Token_1410945D0 tToken = { pRegistry, nId };
    pResult->tToken = tToken;
    // The vtable is stored through a volatile pointer so it stays after the token copy, as retail does (not original).
    *(const void* volatile*)&pResult->pVtbl = g_00000001416CFFD0;
    return pResult;
}
