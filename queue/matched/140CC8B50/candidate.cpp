class Allocator_140CC8B50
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

struct Object_140CC8B50
{
    const void* pVtbl;               // 0x00
    char aUnk08[0x550];
    char tMember[0x40];              // 0x558
};

extern const char g_00000001416B1D38[];   // 0x00000001416B1D38
struct Screen_140495420
{
    ~Screen_140495420();   // 0x0000000140495420
};
struct Panel_140603E40
{
    ~Panel_140603E40();   // 0x0000000140603E40
};
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at 0x558 and the
// base, then frees the 0x1408-byte object when bit 0 of the flags is set, through the sized delete when bit 2 is too.
// 0x0000000140CC8B50
Object_140CC8B50* sub_0000000140CC8B50(Object_140CC8B50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416B1D38;
    ((Screen_140495420*)(pThis->tMember))->~Screen_140495420();
    ((Panel_140603E40*)pThis)->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140CC8B50*>((char*)&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1408);
    }
    return pThis;
}
