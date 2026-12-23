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

struct Base_140675420
{
    char ab000[0x1B8];
    ~Base_140675420();   // 0x0000000140675420
};

struct Element_1404E4120
{
    char ab00[0xB8];
    ~Element_1404E4120();   // 0x00000001404E4120
};

// Five rows of ten 0xB8-byte elements on top of the base.
struct Object_1404E3F60 : Base_140675420
{
    Element_1404E4120 aFirst[10];           // 0x01B8
    Element_1404E4120 aSecond[10];          // 0x08E8
    Element_1404E4120 aThird[10];           // 0x1018
    Element_1404E4120 aFourth[10];          // 0x1748
    Element_1404E4120 aFifth[10];           // 0x1E78
};

// Deleting destructor: destroys the object, then frees it if asked.
// 0x00000001404E3F60
Object_1404E3F60* sub_00000001404E3F60(Object_1404E3F60* pThis, unsigned int nFlags)
{
    pThis->~Object_1404E3F60();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x25B8);
    }
    return pThis;
}
