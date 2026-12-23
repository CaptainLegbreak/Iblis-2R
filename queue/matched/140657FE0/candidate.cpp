class Allocator_140657FE0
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

struct Widget_140657E90
{
    ~Widget_140657E90();   // 0x0000000140657E90
};
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): destroys the object, then frees it when bit 0 of the
// flags is set, through the sized delete when bit 2 is also set.
// 0x0000000140657FE0
void* sub_0000000140657FE0(void* pObject, unsigned int nFlags)
{
    ((Widget_140657E90*)pObject)->~Widget_140657E90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140657FE0*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x208);
    }
    return pObject;
}
