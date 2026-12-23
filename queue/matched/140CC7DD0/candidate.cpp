struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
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

// Deleting destructor: destroys the member and the base, then frees the object if asked.
// 0x0000000140CC7DD0
char* sub_0000000140CC7DD0(char* pThis, unsigned int nFlags)
{
    sub_0000000140900760((Map_140900760*)(pThis + 0x1C0));
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1E0);
    }
    return pThis;
}
