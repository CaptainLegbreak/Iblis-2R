// Accessor shape read from the disassembly.

class Allocator_140C69040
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

void sub_0000000140186700(void* pObject);   // 0x0000000140186700
// iblis: differs the object is passed as untyped memory here; the other unit names its record type
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

// Scalar deleting destructor (compiler-made in the original): destroys the object, then frees it when bit 0 of the
// flags is set, through the sized delete when bit 2 is also set.
// 0x0000000140C69040
void* sub_0000000140C69040(void* pObject, unsigned int nFlags)
{
    sub_0000000140186700(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140C69040*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xa90);
    }
    return pObject;
}
