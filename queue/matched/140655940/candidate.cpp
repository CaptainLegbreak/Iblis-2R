// Deleting destructor: runs the destructor, then frees when bit 0 is set: sized delete when bit 2 is set,
// otherwise through the global allocator's Free.
struct Allocator_141998D18
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140605B70(void* pObject);   // 0x0000000140605B70
// iblis: differs the destructor is only called here, with no layout for the object in this unit
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the sized-delete call passes the object and its size; the folded definition ignores both

// 0x0000000140655940
void* sub_0000000140655940(void* pObject, unsigned int nFlags)
{
    sub_0000000140605B70(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_141998D18*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1C8);
    }
    return pObject;
}
