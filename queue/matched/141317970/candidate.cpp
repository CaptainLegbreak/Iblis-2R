#include "D2R/Allocator.h"
#include <intrin.h>
#pragma intrinsic(_InterlockedDecrement, _InterlockedExchangeAdd)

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

struct String_141317970
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    ~String_141317970()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct RefCount_141317970
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();    // +0x10
    virtual void DeleteThis(); // +0x18
    long volatile nUses;       // 0x08
    long volatile nWeaks;      // 0x0C

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
    void DecwrefLast()
    {
        long n = _InterlockedExchangeAdd(&nWeaks, -1);
        if (n - 1 == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct SharedPtr_141317970
{
    void* pObject;                          // 0x00
    RefCount_141317970* pRefCount;          // 0x08

    ~SharedPtr_141317970()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct WeakPtr_141317970
{
    void* pObject;                          // 0x00
    RefCount_141317970* pRefCount;          // 0x08

    ~WeakPtr_141317970()
    {
        if (pRefCount)
            pRefCount->DecwrefLast();
    }
};

class Callable_141317970
{
public:
    virtual void Destroy(int nFlags);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141317970
{
    unsigned long long aWords[5];

    Callable_141317970* GetObject()
    {
        return (*(const unsigned char*)this & 1) ? (Callable_141317970*)(aWords[0] & ~1ull) : (Callable_141317970*)this;
    }
    ~Function_141317970()
    {
        if (Callable_141317970* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Payload_141317970
{
    void* p00;                              // 0x00
    String_141317970 tFirst;                // 0x08
    String_141317970 tSecond;               // 0x30
    WeakPtr_141317970 tWeak;                // 0x58
    SharedPtr_141317970 tShared;            // 0x68
    String_141317970 tThird;                // 0x78
    Function_141317970 tCallback;           // 0xA0
};

struct Node_141317970
{
    char pad00[0x18];
    Payload_141317970* pPayload;            // 0x18
};

struct Deleter_141317970
{
    void Delete(Node_141317970* pNode);
};

// 0x0000000141317970
void Deleter_141317970::Delete(Node_141317970* pNode)
{
    if (Payload_141317970* pPayload = pNode->pPayload)
        delete pPayload;
    GetAllocator()->Free(pNode);
}
