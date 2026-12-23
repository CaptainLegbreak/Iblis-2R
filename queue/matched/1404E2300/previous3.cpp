struct IAllocator_00000001404E2300
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes the block and its size
struct Object_1404E25E0;
void sub_00000001404E25E0(Object_1404E25E0* pThis);   // 0x00000001404E25E0
struct Object_1404E24F0;
void sub_00000001404E24F0(Object_1404E24F0* pThis);   // 0x00000001404E24F0
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

// 0x00000001404E2300
char* sub_00000001404E2300(char* pThis, unsigned int nFlags)
{
    sub_00000001404E25E0((Object_1404E25E0*)(pThis + 0x1A40));
    sub_00000001404E24F0((Object_1404E24F0*)(pThis + 0x180));
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001404E2300*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1B90);
    }
    return pThis;
}
