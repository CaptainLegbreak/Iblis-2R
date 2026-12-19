#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Control_1405F1FD0
{
    void** vtable;
    long strong;
    long weak;
};

// The control block half of a shared pointer.
struct SharedRef_1405F1FD0
{
    Control_1405F1FD0* control;

    __forceinline ~SharedRef_1405F1FD0()
    {
        auto p = control;
        if (p && _InterlockedExchangeAdd(&p->strong, -1) == 1)
        {
            reinterpret_cast<void (*)(Control_1405F1FD0*)>(p->vtable[2])(p);
            if (_InterlockedExchangeAdd(&p->weak, -1) == 1)
                reinterpret_cast<void (*)(Control_1405F1FD0*)>(p->vtable[3])(p);
        }
    }
};

struct Buffer_1405F1FD0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Buffer_1405F1FD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1405F1FD0
{
    void* p00;                              // 0x00
    SharedRef_1405F1FD0 tFirst;             // 0x08
    Buffer_1405F1FD0 tBuffer;               // 0x10
    char pad28[0xA8];
    SharedRef_1405F1FD0 tLast;              // 0xD0

    ~Object_1405F1FD0();
};

// Destructor: releases the shared pointer at 0xD0, frees the owned buffer, then releases the shared pointer at 0x08.
// 0x00000001405F1FD0
Object_1405F1FD0::~Object_1405F1FD0()
{
}
