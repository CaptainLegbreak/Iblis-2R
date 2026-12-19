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

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_141147BC0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141147BC0
{
    unsigned long long nWord;
    unsigned long long aCapture[4];
    ~Function_141147BC0()
    {
        Callable_141147BC0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141147BC0*)(nWord & ~1ull) : (Callable_141147BC0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// The same callable with a larger inline buffer.
struct BigFunction_141147BC0
{
    unsigned long long nWord;
    unsigned long long aCapture[10];
    ~BigFunction_141147BC0()
    {
        Callable_141147BC0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141147BC0*)(nWord & ~1ull) : (Callable_141147BC0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct SharedPtr_141147BC0
{
    ~SharedPtr_141147BC0()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct ArrayHolder_141147BC0
{
    char aData[0x20];
    ~ArrayHolder_141147BC0() { sub_000000014005CC30((Array_14005CC30*)this); }
};

struct Buffer_141147BC0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10   negative: storage not owned
    ~Buffer_141147BC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_141147BC0
{
    Function_141147BC0 tFirst;                  // 0x00
    BigFunction_141147BC0 tSecond;              // 0x28
    SharedPtr_141147BC0 tShared;                // 0x80
    ArrayHolder_141147BC0 tArray;               // 0x90
    Buffer_141147BC0 tBuffer;                   // 0xB0
};

// Destroys the object's members in reverse: the owned buffer, the array, the shared reference and both callables.
// 0x0000000141147BC0
void sub_0000000141147BC0(Object_141147BC0* pObject)
{
    pObject->~Object_141147BC0();
}
