class Allocator_140D4C8D0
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

struct Object_140D4C8D0
{
    const void* pVtbl;               // 0x00
    char aUnk08[0x550];
    char tMember[0x40];              // 0x558
};

extern const char g_000000014179F2F8[];   // 0x000000014179F2F8
struct Screen_1404E1C00
{
    ~Screen_1404E1C00();   // 0x00000001404E1C00
};
struct Panel_1406736F0
{
    ~Panel_1406736F0();   // 0x00000001406736F0
};
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at 0x558 and the
// base, then frees the 0x1408-byte object when bit 0 of the flags is set, through the sized delete when bit 2 is too.
// 0x0000000140D4C8D0
Object_140D4C8D0* sub_0000000140D4C8D0(Object_140D4C8D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014179F2F8;
    ((Screen_1404E1C00*)(pThis->tMember))->~Screen_1404E1C00();
    ((Panel_1406736F0*)pThis)->~Panel_1406736F0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140D4C8D0*>((char*)&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1408);
    }
    return pThis;
}
