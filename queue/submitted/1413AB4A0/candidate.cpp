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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413AB4A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline ~String_1413AB4A0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Handle_14131F350
{
    unsigned long long* Restart();   // 0x000000014131F350
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_1413AB4A0;
struct RefCount_1413AB4A0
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
struct SharedPtr_1413AB4A0
{
    Object_1413AB4A0* pObject;              // 0x00
    RefCount_1413AB4A0* pRep;               // 0x08

    __forceinline ~SharedPtr_1413AB4A0()
    {
        if (pRep)
        {
            RefCount_1413AB4A0* p = pRep;
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                    p->DeleteThis();
            }
        }
    }
};
struct WeakPtr_1413AB4A0
{
    Object_1413AB4A0* pObject;              // 0x00
    RefCount_1413AB4A0* pRep;               // 0x08

    __forceinline ~WeakPtr_1413AB4A0()
    {
        if (RefCount_1413AB4A0* p = pRep)
        {
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};

// The caller's function object: in place, or a pointer with bit 0 set when it is on the heap.
struct Callable_1413AB4A0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nReason, const bool& bDone, SharedPtr_1413AB4A0* pResult);
};
struct Function_1413AB4A0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Callable_1413AB4A0* Get()
    {
        return tTagged.bHeap ? (Callable_1413AB4A0*)(tTagged.nValue & ~1ull) : (Callable_1413AB4A0*)&tTagged;
    }
    __forceinline ~Function_1413AB4A0()
    {
        Callable_1413AB4A0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Sink_1413AB4A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnClosed(void* pTag);      // 0x20
};
struct Connection_1413AB4A0
{
    Sink_1413AB4A0* pSink;                  // 0x000
    char pad008[0x140];
    char* pTimer;                           // 0x148
};

// A request waiting on its connection.
struct Request_1413AB4A0
{
    Connection_1413AB4A0* pConnection;      // 0x00
    String_1413AB4A0 sFirst;                // 0x08
    String_1413AB4A0 sSecond;               // 0x30
    Function_1413AB4A0 tDone;               // 0x58
    WeakPtr_1413AB4A0 pOwner;               // 0x80
    SharedPtr_1413AB4A0 pFirst;             // 0x90
    SharedPtr_1413AB4A0 pResult;            // 0xA0
    SharedPtr_1413AB4A0 pLast;              // 0xB0
    void* pTag;                             // 0xC0
};

static __forceinline void Drop_1413AB4A0(RefCount_1413AB4A0* p)
{
    if (p)
        p->Release();
}

// Ends the request: restarts the connection's timer, tells the caller's function and the connection's sink, then
// destroys the request's members.
// 0x00000001413AB4A0
void sub_00000001413AB4A0(Request_1413AB4A0* pThis)
{
    if (char* pTimer = pThis->pConnection->pTimer)
        reinterpret_cast<Handle_14131F350*>(pTimer + 0xE0)->Restart();
    bool bDone = false;
    int nReason = 3;
    pThis->tDone.Get()->Invoke(nReason, bDone, &pThis->pResult);
    pThis->pConnection->pSink->OnClosed(pThis->pTag);
    pThis->pLast.~SharedPtr_1413AB4A0();
    Drop_1413AB4A0(pThis->pResult.pRep);
    pThis->pFirst.~SharedPtr_1413AB4A0();
    pThis->pOwner.~WeakPtr_1413AB4A0();
    pThis->tDone.~Function_1413AB4A0();
    pThis->sSecond.~String_1413AB4A0();
    pThis->sFirst.~String_1413AB4A0();
}
