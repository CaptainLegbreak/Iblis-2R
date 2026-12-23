struct Object_1406579A0;
void sub_0000000140666FD0(Object_1406579A0* pThis);   // 0x0000000140666FD0
// iblis: differs the tree defines it as a destructor; called here as a plain function on the base and the member
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
#define g_Allocator_140D4F4C0 (*reinterpret_cast<IAllocator_00000001415B6610*>((char*)&g_0000000141A87F18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A named object (base at 0, destroyed by 140666FD0) with a string, a block and a second named member.
struct Object_140D4F4C0
{
    char pad000[0x88];
    void* pText;                            // 0x088
    char pad090[8];
    long long nTextCapacity;                // 0x098 (negative: buffer not owned)
    char pad0A0[0x48];
    void* pBlock;                           // 0x0E8
    char pad0F0[8];
    char tMember[0x98];                     // 0x0F8 (a named object)
};

// Scalar deleting destructor: destroys the member object, frees the block and the string, runs the base destructor,
// then frees the 0x190-byte object when asked (sized when flag 4 is set).
// 0x0000000140D4F4C0
Object_140D4F4C0* sub_0000000140D4F4C0(Object_140D4F4C0* pThis, unsigned int nFlags)
{
    sub_0000000140666FD0((Object_1406579A0*)pThis->tMember);
    if (pThis->pBlock)
        g_Allocator_140D4F4C0.Free(pThis->pBlock);
    if (pThis->nTextCapacity >= 0)
    {
        void* pText = pThis->pText;
        sub_0000000140BB4BD0()->Free(pText);
    }
    sub_0000000140666FD0((Object_1406579A0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140D4F4C0.Free(pThis);
        else
            sub_000000014005F410(pThis, 0x190);
    }
    return pThis;
}
