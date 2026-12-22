// Destructor: drops a shared reference, frees the text, then drops the other reference (members destroyed in reverse order).
#include <atomic>
#include <intrin.h>
#include <intrin.h>

class RefCount_00000001405F1FD0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001405F1FD0
{
    void* pObject;
    RefCount_00000001405F1FD0* pRef;

    __forceinline ~SharedPtr_00000001405F1FD0()
    {
        RefCount_00000001405F1FD0* p = pRef;
        if (p && ((*(std::atomic<int>*)(&p->nUses)).fetch_sub(1) - 1) == 0)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1405F1FD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative while the text is in the buffer
    char aBuffer[0xA0];                     // 0x18

    __forceinline ~String_1405F1FD0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_00000001405F1FD0
{
    SharedPtr_00000001405F1FD0 tFirst;      // 0x00
    String_1405F1FD0 tText;                 // 0x10
    SharedPtr_00000001405F1FD0 tSecond;     // 0x38

    __forceinline ~Object_00000001405F1FD0() {}
};

// 0x00000001405F1FD0
void sub_00000001405F1FD0(Object_00000001405F1FD0* pThis)
{
    pThis->~Object_00000001405F1FD0();
}
