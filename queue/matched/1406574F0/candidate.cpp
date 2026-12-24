struct Object_00000001405F7690;
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};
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

void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0
extern void* g_0000000141659CC0[];   // 0x0000000141659CC0
extern void* g_00000001416524E8[];   // 0x00000001416524E8

// Deleting destructor: destroys the member at 0xB0 and the base, then frees the 0x1F0-byte object if asked.
// 0x00000001406574F0
Object_00000001405F7690* sub_00000001406574F0(Object_00000001405F7690* pThis, unsigned int nFlags)
{
    *(void***)pThis = g_0000000141659CC0;
    sub_00000001401865C0((char*)pThis + 0xB0);
    *(void***)pThis = g_00000001416524E8;
    pThis->~Object_00000001405F7690();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1F0);
    }
    return pThis;
}
