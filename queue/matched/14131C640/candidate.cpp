extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14131C640
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline ~String_14131C640()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Handle_141298DA0
{
    unsigned long long* Restart();   // 0x0000000141298DA0
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Object_14131C640;
struct RefCount_14131C640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
    __forceinline void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
};
struct SharedPtr_14131C640
{
    Object_14131C640* pObject;              // 0x00
    RefCount_14131C640* pRep;               // 0x08

    __forceinline ~SharedPtr_14131C640()
    {
        if (pRep)
        {
            RefCount_14131C640* p = pRep;
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                    p->DeleteThis();
            }
        }
    }
};
struct WeakPtr_14131C640
{
    Object_14131C640* pObject;              // 0x00
    RefCount_14131C640* pRep;               // 0x08

    __forceinline ~WeakPtr_14131C640()
    {
        if (RefCount_14131C640* p = pRep)
        {
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};

// The caller's function object: in place, or a pointer with bit 0 set when it is on the heap.
struct Callable_14131C640
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nReason, const bool& bDone, SharedPtr_14131C640* pResult);
};
struct Function_14131C640
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Callable_14131C640* Get()
    {
        return tTagged.bHeap ? (Callable_14131C640*)(tTagged.nValue & ~1ull) : (Callable_14131C640*)&tTagged;
    }
    __forceinline ~Function_14131C640()
    {
        Callable_14131C640* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Sink_14131C640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnClosed(void* pTag);      // 0x20
};
struct Connection_14131C640
{
    Sink_14131C640* pSink;                  // 0x000
    char pad008[0x140];
    char* pTimer;                           // 0x148
};

// A request waiting on its connection.
struct Request_14131C640
{
    Connection_14131C640* pConnection;      // 0x00
    String_14131C640 sFirst;                // 0x08
    String_14131C640 sSecond;               // 0x30
    Function_14131C640 tDone;               // 0x58
    WeakPtr_14131C640 pOwner;               // 0x80
    SharedPtr_14131C640 pFirst;             // 0x90
    SharedPtr_14131C640 pResult;            // 0xA0
    SharedPtr_14131C640 pLast;              // 0xB0
    void* pTag;                             // 0xC0
};

static __forceinline void Drop_14131C640(RefCount_14131C640* p)
{
    if (p)
        p->Release();
}

// Ends the request: restarts the connection's timer, tells the caller's function and the connection's sink, then
// destroys the request's members.
// 0x000000014131C640
void sub_000000014131C640(Request_14131C640* pThis)
{
    if (char* pTimer = pThis->pConnection->pTimer)
        reinterpret_cast<Handle_141298DA0*>(pTimer + 0xE0)->Restart();
    bool bDone = false;
    int nReason = 3;
    pThis->tDone.Get()->Invoke(nReason, bDone, &pThis->pResult);
    pThis->pConnection->pSink->OnClosed(pThis->pTag);
    pThis->pLast.~SharedPtr_14131C640();
    Drop_14131C640(pThis->pResult.pRep);
    pThis->pFirst.~SharedPtr_14131C640();
    pThis->pOwner.~WeakPtr_14131C640();
    pThis->tDone.~Function_14131C640();
    pThis->sSecond.~String_14131C640();
    pThis->sFirst.~String_14131C640();
}
