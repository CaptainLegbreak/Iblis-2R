extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Argument_14106F9F0;
struct Event_14106F9F0
{
    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};

extern void* g_00000001416D2390[];   // 0x00000001416D2390

// One queued item: a polymorphic record of 0x58 bytes.
struct Item_1410969D0
{
    virtual void Destroy(int nFlags);
    char pad08[0x50];
};

struct Items_1410969D0
{
    Item_1410969D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Items_1410969D0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Items_1410969D0()
    {
        Item_1410969D0* pEnd = pData + nSize;
        for (Item_1410969D0* p = pData; p != pEnd; ++p)
            p->Destroy(0);
        Item_1410969D0* pBegin = pData;
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pBegin);
    }
};

struct Owner_1410969D0;
struct Self_1410969D0;

class Callable_1410969D0
{
public:
    virtual void Destroy(int nFlags);
    virtual void Call(void* pArgument);
};

// The lambda that takes the queued items over.
struct Take_1410969D0
{
    Owner_1410969D0* pOwner;
    void* pMember;
    Items_1410969D0* pItems;
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1410969D0
{
    unsigned long long aWords[5];

    Function_1410969D0(Take_1410969D0&& tTake)
    {
        struct Impl { void** pVtbl; Take_1410969D0 tTake; };
        Impl* pImpl = reinterpret_cast<Impl*>(aWords);
        pImpl->tTake = tTake;
        pImpl->pVtbl = g_00000001416D2390;
    }
    Callable_1410969D0* GetObject()
    {
        return (*(const unsigned char*)this & 1) ? (Callable_1410969D0*)(aWords[0] & ~1ull) : (Callable_1410969D0*)this;
    }
    void operator()(void* pArgument)
    {
        GetObject()->Call(pArgument);
    }
    ~Function_1410969D0()
    {
        if (Callable_1410969D0* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Owner_1410969D0
{
    char pad000[0x78];
    Event_14106F9F0 tEvent;                 // 0x078
    char pad079[0x2A8 - 0x79];
    char tSource[8];                        // 0x2A8
    char pad2B0[0x390 - 0x2B0];
    void* pQueue;                           // 0x390
    void* tLock;                            // 0x398

    void WithQueue(Function_1410969D0&& fn)
    {
        AcquireSRWLockExclusive(&tLock);
        fn(pQueue);
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Self_1410969D0
{
    void* pVtbl;                            // 0x00
    Owner_1410969D0* pOwner;                // 0x08
    char tMember[8];                        // 0x10

    void Flush();
};

// 0x00000001410969D0
void Self_1410969D0::Flush()
{
    Items_1410969D0 tItems;
    alignas(16) Take_1410969D0 tTake{ pOwner, tMember, &tItems };
    pOwner->WithQueue(static_cast<Take_1410969D0&&>(tTake));
    Item_1410969D0* pEnd = tItems.pData + tItems.nSize;
    for (Item_1410969D0* p = tItems.pData; p != pEnd; ++p)
        pOwner->tEvent.Broadcast(*(Argument_14106F9F0*)pOwner->tSource, *(Argument_14106F9F0*)p);
}
