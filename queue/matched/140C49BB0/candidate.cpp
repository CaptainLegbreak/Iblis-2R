extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

struct IAllocator_141998D18
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_00000001405F4490(void* pThis);   // 0x00000001405F4490
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_00000001405F7690(void* pThis);   // 0x00000001405F7690
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx

extern const char g_00000001416A90E8[];   // 0x00000001416A90E8

struct Object_140C49BB0
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0xD0];
    void* pData;                            // 0xD8
    char unk0xE0[8];
    long long nCapacity;                    // 0xE8, negative: storage not owned
};

// Scalar deleting destructor: releases the owned buffer at 0xD8, runs the member destructor at 0xC8 and the base
// destructor, then frees the object when bit 0 of the flags is set.
// 0x0000000140C49BB0
Object_140C49BB0* sub_0000000140C49BB0(Object_140C49BB0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416A90E8;
    _ReadWriteBarrier();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
    sub_00000001405F4490(reinterpret_cast<char*>(pThis) + 0xC8);
    sub_00000001405F7690(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xF0);
    }
    return pThis;
}
