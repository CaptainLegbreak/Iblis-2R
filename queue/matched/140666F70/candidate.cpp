class Allocator_140666F70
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

void sub_0000000140666FD0(void* pObject);   // 0x0000000140666FD0
// iblis: differs the deleting destructor passes the object as untyped memory; the other unit names its record type
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): destroys the object, then frees it when bit 0 of the
// flags is set, through the sized delete when bit 2 is also set.
// 0x0000000140666F70
void* sub_0000000140666F70(void* pObject, unsigned int nFlags)
{
    sub_0000000140666FD0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140666F70*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x88);
    }
    return pObject;
}
