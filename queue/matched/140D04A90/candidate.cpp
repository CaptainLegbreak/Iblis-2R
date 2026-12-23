class Allocator_140D04A90
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140D04A90
{
    const void* pVtbl;               // 0x00
    char aUnk08[0xA0];
    char tMember[0x38];              // 0xA8
};

extern const char g_000000014179ABC0[];   // 0x000000014179ABC0
void sub_0000000140663DD0(void* pMember);   // 0x0000000140663DD0
// iblis: differs this caller passes only the member (rcx); the other units' extra arguments are not set up here
struct Object_1406579A0;
void sub_0000000140666FD0(Object_1406579A0* pBase);   // 0x0000000140666FD0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at 0xA8 and the
// base, then frees the 0xE0-byte object when bit 0 of the flags is set, through the sized delete when bit 2 is too.
// 0x0000000140D04A90
Object_140D04A90* sub_0000000140D04A90(Object_140D04A90* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014179ABC0;
    sub_0000000140663DD0(pThis->tMember);
    sub_0000000140666FD0(reinterpret_cast<Object_1406579A0*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140D04A90*>((char*)&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xE0);
    }
    return pThis;
}
