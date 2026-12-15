struct Object_1401EF030
{
    const void* pVtbl;           // 0x000
    char pad008[0x1B0];
    int n1B8;                    // 0x1B8
    bool b1BC;                   // 0x1BC
};
extern const char g_00000001417210C0[];   // 0x00000001417210C0
// An optional int (std::optional layout): the value, then the engaged flag.
struct OptionalInt_1401EF030
{
    int nValue;     // 0x00
    bool bHas;      // 0x04

    void Assign(int n)
    {
        if (bHas)
        {
            nValue = n;
        }
        else
        {
            nValue = n;
            bHas = true;
        }
    }
};
extern OptionalInt_1401EF030 g_0000000141E14C38;   // 0x0000000141E14C38
void sub_000000014066E3D0(Object_1401EF030* pThis);   // 0x000000014066E3D0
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
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

// Deleting destructor: when the object holds a value and its flag is set, stores the value in the optional at 0x141E14C38;
// then runs the base destructor and frees the 0x1D0-byte object if asked.
// 0x00000001401EF030
Object_1401EF030* sub_00000001401EF030(Object_1401EF030* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417210C0;
    if (pThis->n1B8 != -1 && pThis->b1BC)
    {
        g_0000000141E14C38.Assign(pThis->n1B8);
    }
    sub_000000014066E3D0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1D0);
    }
    return pThis;
}
