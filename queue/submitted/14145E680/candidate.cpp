// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
};
struct Message_0000000141489AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
    __forceinline void CopyFrom(const Message_0000000141489AA0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
// A shared pointer whose count is read again after each call.
__forceinline long Drop(volatile long* const pn) { return _InterlockedExchangeAdd(pn, -1); }
struct SharedPtr_14145FEC0
{
    Message_0000000141489AA0* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline ~SharedPtr_14145FEC0()
    {
        if (pRep && Drop(&pRep->nUses) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            long nLeft = Drop(&p->nWeaks);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
Shared<Message_0000000141489AA0> sub_00000001414512D0(const Message_0000000141489AA0& tFrom);   // 0x00000001414512D0
SharedPtr_14145FEC0 sub_000000014145FEC0();   // 0x000000014145FEC0

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock
{
    CRITICAL_SECTION& pSection;
    __forceinline explicit Lock(CRITICAL_SECTION* p) : pSection(*p) { EnterCriticalSection(p); }
    __forceinline ~Lock() { LeaveCriticalSection(&pSection); }
};
struct Session_14145FAE0
{
    Shared<Message_0000000141489AA0> tMessage;   // 0x00

    bool sub_000000014145FC60(const SharedPtr_14145FEC0& tNew);   // 0x000000014145FC60

    // Applies a message on top of the one it has; false when that changes nothing.
    __forceinline bool Merge(const Message_0000000141489AA0& tMore)
    {
        SharedPtr_14145FEC0 tNew = sub_000000014145FEC0();
        if (tMessage.pObject == &tMore)
            return true;
        Message_0000000141489AA0* const pNew = tNew.pObject;
        pNew->CopyFrom(*tMessage.pObject);
        pNew->MergeFrom(tMore);
        return sub_000000014145FC60(tNew);
    }
};
struct Sender_14145FF80
{
    void sub_000000014145FF80(const Message_0000000141489AA0* pMessage, int nLimit);   // 0x000000014145FF80
};
struct Options_14145E680
{
    char a00[0xfc];
    int nLimit;                             // 0xfc
};
struct Service_14145E680
{
    char a00[0x18];
    Options_14145E680* pOptions;            // 0x18
    char a20[0x28 - 0x20];
    CRITICAL_SECTION tLock;                 // 0x28
    char a50[0x70 - 0x50];
    Session_14145FAE0* pSession;            // 0x70
    char a78[0x80 - 0x78];
    Sender_14145FF80* pSender;              // 0x80

    bool sub_000000014145E680(const Message_0000000141489AA0& tMore);
};

// Merges a message into the session's under the lock and passes the result on.
// 0x000000014145E680
bool Service_14145E680::sub_000000014145E680(const Message_0000000141489AA0& tMore)
{
    Lock tGuard{&tLock};
    
    if (!pSession->Merge(tMore))
        return false;
    pSender->sub_000000014145FF80(pSession->tMessage.pObject, pOptions->nLimit);
    return true;
}
