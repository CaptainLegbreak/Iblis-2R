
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

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct HeapBuffer_14081B5A0
{
    Buffer tBuffer;
    ~HeapBuffer_14081B5A0()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct RefCount_14081B5A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_14081B5A0
{
    void* pObject;                          // 0x00
    RefCount_14081B5A0* pRefCount;          // 0x08
    ~SharedPtr_14081B5A0()
    {
        RefCount_14081B5A0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Object_14081B5A0
{
    HeapBuffer_14081B5A0 tBuffer;           // 0x00
    char aUnk18[0x80];
    SharedPtr_14081B5A0 tShared;            // 0x98
};

// Destroys the object: drops the shared reference at 0x98, then frees the buffer at 0x00.
// 0x000000014081B5A0
void sub_000000014081B5A0(Object_14081B5A0* pObject)
{
    pObject->~Object_14081B5A0();
}
