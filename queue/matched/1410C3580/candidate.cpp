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

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_1410C3580
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1410C3580
{
    unsigned long long nWord;
    unsigned long long aCapture[4];
    ~Function_1410C3580()
    {
        Callable_1410C3580* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410C3580*)(nWord & ~1ull) : (Callable_1410C3580*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// The same callable with a larger inline buffer.
struct BigFunction_1410C3580
{
    unsigned long long nWord;
    unsigned long long aCapture[10];
    ~BigFunction_1410C3580()
    {
        Callable_1410C3580* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410C3580*)(nWord & ~1ull) : (Callable_1410C3580*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct SharedPtr_1410C3580
{
    ~SharedPtr_1410C3580()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct ArrayHolder_1410C3580
{
    char aData[0x20];
    ~ArrayHolder_1410C3580() { sub_000000014005CC40((Array_14005CC40*)this); }
};

struct Buffer_1410C3580
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10   negative: storage not owned
    ~Buffer_1410C3580()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1410C3580
{
    Function_1410C3580 tFirst;                  // 0x00
    BigFunction_1410C3580 tSecond;              // 0x28
    SharedPtr_1410C3580 tShared;                // 0x80
    ArrayHolder_1410C3580 tArray;               // 0x90
    Buffer_1410C3580 tBuffer;                   // 0xB0
};

// Destroys the object's members in reverse: the owned buffer, the array, the shared reference and both callables.
// 0x00000001410C3580
void sub_00000001410C3580(Object_1410C3580* pObject)
{
    pObject->~Object_1410C3580();
}
