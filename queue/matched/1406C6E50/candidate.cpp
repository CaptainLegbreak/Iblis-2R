struct Object_0000000140666FD0;
struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};
void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
extern void* g_00000001417468D0[];   // 0x00000001417468D0
extern void* g_000000014173F178[];   // 0x000000014173F178

// Deleting destructor: destroys the member at 0xB0 and the base, then frees the 0x1F0-byte object if asked.
// 0x00000001406C6E50
Object_0000000140666FD0* sub_00000001406C6E50(Object_0000000140666FD0* pThis, unsigned int nFlags)
{
    *(void***)pThis = g_00000001417468D0;
    sub_00000001401C89E0((char*)pThis + 0xB0);
    *(void***)pThis = g_000000014173F178;
    pThis->~Object_0000000140666FD0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1F0);
    }
    return pThis;
}
