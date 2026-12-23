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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

struct IAllocator_141A87F18
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_141A87F18 g_0000000141A87F18;   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

void sub_0000000140663DD0(void* pThis);   // 0x0000000140663DD0
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_0000000140666FD0(void* pThis);   // 0x0000000140666FD0
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx

extern const char g_0000000141796450[];   // 0x0000000141796450

struct Object_140CC4E00
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0xD0];
    void* pData;                            // 0xD8
    char unk0xE0[8];
    long long nCapacity;                    // 0xE8, negative: storage not owned
};

// Scalar deleting destructor: releases the owned buffer at 0xD8, runs the member destructor at 0xC8 and the base
// destructor, then frees the object when bit 0 of the flags is set.
// 0x0000000140CC4E00
Object_140CC4E00* sub_0000000140CC4E00(Object_140CC4E00* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141796450;
    _ReadWriteBarrier();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
    sub_0000000140663DD0(reinterpret_cast<char*>(pThis) + 0xC8);
    sub_0000000140666FD0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xF0);
    }
    return pThis;
}
