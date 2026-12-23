// Deleting destructor: runs the destructor, then frees when bit 0 is set: sized delete when bit 2 is set,
// otherwise through the global allocator's Free.
struct Allocator_141A87F18
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_0000000140675420(void* pObject);   // 0x0000000140675420
// iblis: differs the destructor is only called here, with no layout for the object in this unit
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the sized-delete call passes the object and its size; the folded definition ignores both

// 0x00000001406C5220
void* sub_00000001406C5220(void* pObject, unsigned int nFlags)
{
    sub_0000000140675420(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_141A87F18*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1C8);
    }
    return pObject;
}
