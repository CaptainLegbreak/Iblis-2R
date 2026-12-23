struct Object_0000000140D0C4E0
{
    char unk0x00[0x180];
    char tTree180[0x30];                    // 0x180
    char tTree1B0[0x58];                    // 0x1B0
};

struct Tree;
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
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

// Deleting destructor: clears the two trees at +0x1B0 and +0x180, runs the base destructor, then frees the 0x208-byte object if asked.
// 0x0000000140D0C4E0
Object_0000000140D0C4E0* sub_0000000140D0C4E0(Object_0000000140D0C4E0* pThis, unsigned int nFlags)
{
    sub_00000001401046B0((Tree*)pThis->tTree1B0);
    sub_00000001401046B0((Tree*)pThis->tTree180);
    ((Widget_14066E3D0*)((char*)pThis))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x208);
    }
    return pThis;
}
