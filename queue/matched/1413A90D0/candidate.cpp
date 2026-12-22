#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1413A90D0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_1413A90D0()
    {
        RefCount_1401B1C30* pCount = pRep;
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

struct WeakPtr_1413A90D0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~WeakPtr_1413A90D0()
    {
        RefCount_1401B1C30* pCount = pRep;
        if (pCount)
        {
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// Blizzard's string: the capacity's top bit is set while the text is not owned.
struct String_1413A90D0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x10];                         // 0x18

    ~String_1413A90D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The callable the tagged slot holds: slot 0 destroys it, slot 1 is the call.
struct Callable_1413A90D0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const int* pEvent, SharedPtr_1413A90D0* pSender);
};

struct Function_1413A90D0
{
    Tagged14005F1C0 tTagged;                    // 0x00
    char aStorage[0x20];                        // 0x08

    Callable_1413A90D0* Get() { return tTagged.bHeap ? (Callable_1413A90D0*)(tTagged.nValue & ~1ull) : (Callable_1413A90D0*)this; }

    ~Function_1413A90D0()
    {
        if (Callable_1413A90D0* pHeld = Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Watcher_1413A90D0
{
    char pad0x00[0x18];
    String_1413A90D0 sFirst;                    // 0x18
    String_1413A90D0 sSecond;                   // 0x40
    Function_1413A90D0 tCallback;               // 0x68
    WeakPtr_1413A90D0 tOwner;                   // 0x90
    SharedPtr_1413A90D0 tSelf;                  // 0xA0

    ~Watcher_1413A90D0();
};

// Tells the callback that the watcher is going away (event 2), then destroys the members.
// 0x00000001413A90D0
Watcher_1413A90D0::~Watcher_1413A90D0()
{
    int nEvent = 2;
    tCallback.Get()->Invoke(&nEvent, &tSelf);
}
