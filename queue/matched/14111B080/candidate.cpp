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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};

extern void* g_00000001417BF860[];   // 0x00000001417BF860

// One queued item: a polymorphic record of 0x58 bytes.
struct Item_14111B080
{
    virtual void Destroy(int nFlags);
    char pad08[0x50];
};

struct Items_14111B080
{
    Item_14111B080* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Items_14111B080() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Items_14111B080()
    {
        Item_14111B080* pEnd = pData + nSize;
        for (Item_14111B080* p = pData; p != pEnd; ++p)
            p->Destroy(0);
        Item_14111B080* pBegin = pData;
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pBegin);
    }
};

struct Owner_14111B080;
struct Self_14111B080;

class Callable_14111B080
{
public:
    virtual void Destroy(int nFlags);
    virtual void Call(void* pArgument);
};

// The lambda that takes the queued items over.
struct Take_14111B080
{
    Owner_14111B080* pOwner;
    void* pMember;
    Items_14111B080* pItems;
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14111B080
{
    unsigned long long aWords[5];

    Function_14111B080(Take_14111B080&& tTake)
    {
        struct Impl { void** pVtbl; Take_14111B080 tTake; };
        Impl* pImpl = reinterpret_cast<Impl*>(aWords);
        pImpl->tTake = tTake;
        pImpl->pVtbl = g_00000001417BF860;
    }
    Callable_14111B080* GetObject()
    {
        return (*(const unsigned char*)this & 1) ? (Callable_14111B080*)(aWords[0] & ~1ull) : (Callable_14111B080*)this;
    }
    void operator()(void* pArgument)
    {
        GetObject()->Call(pArgument);
    }
    ~Function_14111B080()
    {
        if (Callable_14111B080* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Owner_14111B080
{
    char pad000[0x78];
    Event_1410F3CD0 tEvent;                 // 0x078
    char pad079[0x2A8 - 0x79];
    char tSource[8];                        // 0x2A8
    char pad2B0[0x390 - 0x2B0];
    void* pQueue;                           // 0x390
    void* tLock;                            // 0x398

    void WithQueue(Function_14111B080&& fn)
    {
        AcquireSRWLockExclusive(&tLock);
        fn(pQueue);
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Self_14111B080
{
    void* pVtbl;                            // 0x00
    Owner_14111B080* pOwner;                // 0x08
    char tMember[8];                        // 0x10

    void Flush();
};

// 0x000000014111B080
void Self_14111B080::Flush()
{
    Items_14111B080 tItems;
    alignas(16) Take_14111B080 tTake{ pOwner, tMember, &tItems };
    pOwner->WithQueue(static_cast<Take_14111B080&&>(tTake));
    Item_14111B080* pEnd = tItems.pData + tItems.nSize;
    for (Item_14111B080* p = tItems.pData; p != pEnd; ++p)
        pOwner->tEvent.Broadcast(*(Argument_1410F3CD0*)pOwner->tSource, *(Argument_1410F3CD0*)p);
}
