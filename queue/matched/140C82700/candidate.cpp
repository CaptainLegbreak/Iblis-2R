class Allocator_140C82700
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_140C82700
{
    const void* pVtbl;               // 0x00
    char aUnk08[0xA0];
    char tMember[0x38];              // 0xA8
};

extern const char g_00000001416AD660[];   // 0x00000001416AD660
void sub_00000001405F4490(void* pMember);   // 0x00000001405F4490
// iblis: differs this caller passes only the member (rcx); the other units' extra arguments are not set up here
struct Object_1405E8060;
void sub_00000001405F7690(Object_1405E8060* pBase);   // 0x00000001405F7690
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at 0xA8 and the
// base, then frees the 0xE0-byte object when bit 0 of the flags is set, through the sized delete when bit 2 is too.
// 0x0000000140C82700
Object_140C82700* sub_0000000140C82700(Object_140C82700* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416AD660;
    sub_00000001405F4490(pThis->tMember);
    sub_00000001405F7690(reinterpret_cast<Object_1405E8060*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140C82700*>((char*)&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xE0);
    }
    return pThis;
}
