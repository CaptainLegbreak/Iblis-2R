// Deleting destructor: sets the class vtable, destroys the three 0x140-byte parts (last first), then frees the object
// if asked.
void sub_00000001401C89E0(void* pThis);   // 0x00000001401C89E0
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
extern void* g_0000000141744D40[];   // 0x0000000141744D40

struct Object_1406B4F40
{
    void** pVtbl;                           // 0x000
    char tFirst[0x140 - 0x008];
    char tSecond[0x140];                    // 0x140
    char tThird[0x158];                     // 0x280
};

// 0x00000001406B4F40
Object_1406B4F40* sub_00000001406B4F40(Object_1406B4F40* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141744D40;
    sub_00000001401C89E0(pThis->tThird);
    sub_00000001401C89E0(pThis->tSecond);
    sub_00000001401C89E0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x3D8);
    }
    return pThis;
}
