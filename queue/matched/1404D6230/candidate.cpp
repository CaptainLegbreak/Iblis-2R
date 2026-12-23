// Deleting destructor: destroys the three member arrays (last to first), runs the base destructor, then frees the
// object if asked (through the sized delete when bit 2 is set).
struct Object_1406579A0;
void sub_0000000140666FD0(Object_1406579A0* pThis);   // 0x0000000140666FD0
// iblis: differs the base destructor, called here as a plain function on the object (as 0x14014D530 does)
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
struct sub_00000001404D6380_Pair;
void sub_00000001404D6380(sub_00000001404D6380_Pair* pPair);   // 0x00000001404D6380
void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00
extern void* g_00000001417367E8[];   // 0x00000001417367E8
struct Object_1404D6230
{
    void** pVtbl;                           // 0x0000
    char aUnk0008[0x158];
    char aFirst[0x15][0x48];                // 0x0160
    char aSecond[0x50][0x40];               // 0x0748
    char aUnk1B48[0x8];
    char aThird[0x14][0x78];                // 0x1B50
};
// 0x00000001404D6230
Object_1404D6230* sub_00000001404D6230(Object_1404D6230* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417367E8;
    for (unsigned long long i = 0x14; i-- != 0;)
        sub_00000001404D6380(reinterpret_cast<sub_00000001404D6380_Pair*>(pThis->aThird[i]));
    for (unsigned long long i = 0x50; i-- != 0;)
        sub_0000000140064A00(pThis->aSecond[i]);
    for (unsigned long long i = 0x15; i-- != 0;)
        sub_0000000140064A00(pThis->aFirst[i]);
    sub_0000000140666FD0(reinterpret_cast<Object_1406579A0*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x24B8);
    }
    return pThis;
}
