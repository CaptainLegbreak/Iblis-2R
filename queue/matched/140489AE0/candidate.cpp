// Deleting destructor: destroys the three member arrays (last to first), runs the base destructor, then frees the
// object if asked (through the sized delete when bit 2 is set).
struct Object_1405E8060;
void sub_00000001405F7690(Object_1405E8060* pThis);   // 0x00000001405F7690
// iblis: differs the base destructor, called here as a plain function on the object (as 0x1401222A0 does)
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct sub_0000000140489C30_Pair;
void sub_0000000140489C30(sub_0000000140489C30_Pair* pPair);   // 0x0000000140489C30
void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00
extern void* g_0000000141649D40[];   // 0x0000000141649D40
struct Object_140489AE0
{
    void** pVtbl;                           // 0x0000
    char aUnk0008[0x158];
    char aFirst[0x15][0x48];                // 0x0160
    char aSecond[0x50][0x40];               // 0x0748
    char aUnk1B48[0x8];
    char aThird[0x14][0x78];                // 0x1B50
};
// 0x0000000140489AE0
Object_140489AE0* sub_0000000140489AE0(Object_140489AE0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141649D40;
    for (unsigned long long i = 0x14; i-- != 0;)
        sub_0000000140489C30(reinterpret_cast<sub_0000000140489C30_Pair*>(pThis->aThird[i]));
    for (unsigned long long i = 0x50; i-- != 0;)
        sub_000000014005FB00(pThis->aSecond[i]);
    for (unsigned long long i = 0x15; i-- != 0;)
        sub_000000014005FB00(pThis->aFirst[i]);
    sub_00000001405F7690(reinterpret_cast<Object_1405E8060*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x24B8);
    }
    return pThis;
}
