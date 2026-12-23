struct Object_1406BE3F0;
struct Array_1406C2080;
void sub_00000001406C2080(Array_1406C2080* pArray);   // 0x00000001406C2080
struct Widget_140657E90
{
    ~Widget_140657E90();   // 0x0000000140657E90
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

// Deleting destructor: destroys the list member at 0x290 and the base, then frees the object if asked.
// 0x00000001406BE3F0
Object_1406BE3F0* sub_00000001406BE3F0(Object_1406BE3F0* pThis, unsigned int nFlags)
{
    sub_00000001406C2080(reinterpret_cast<Array_1406C2080*>(reinterpret_cast<char*>(pThis) + 0x290));
    ((Widget_140657E90*)pThis)->~Widget_140657E90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x4128);
    }
    return pThis;
}
