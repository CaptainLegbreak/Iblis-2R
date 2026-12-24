#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_14131A390
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~SharedPtr_14131A390()
    {
        RefCount_1401742E0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct WeakPtr_14131A390
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~WeakPtr_14131A390()
    {
        RefCount_1401742E0* pCount = pRep;
        if (pCount)
        {
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// Blizzard's string: the capacity's top bit is set while the text is not owned.
struct String_14131A390
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x10];                         // 0x18

    ~String_14131A390()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The callable the tagged slot holds: slot 0 destroys it, slot 1 is the call.
struct Callable_14131A390
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const int* pEvent, SharedPtr_14131A390* pSender);
};

struct Function_14131A390
{
    Tagged14005F1C0 tTagged;                    // 0x00
    char aStorage[0x20];                        // 0x08

    Callable_14131A390* Get() { return tTagged.bHeap ? (Callable_14131A390*)(tTagged.nValue & ~1ull) : (Callable_14131A390*)this; }

    ~Function_14131A390()
    {
        if (Callable_14131A390* pHeld = Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Watcher_14131A390
{
    char pad0x00[0x18];
    String_14131A390 sFirst;                    // 0x18
    String_14131A390 sSecond;                   // 0x40
    Function_14131A390 tCallback;               // 0x68
    WeakPtr_14131A390 tOwner;                   // 0x90
    SharedPtr_14131A390 tSelf;                  // 0xA0

    ~Watcher_14131A390();
};

// Tells the callback that the watcher is going away (event 2), then destroys the members.
// 0x000000014131A390
Watcher_14131A390::~Watcher_14131A390()
{
    int nEvent = 2;
    tCallback.Get()->Invoke(&nEvent, &tSelf);
}
