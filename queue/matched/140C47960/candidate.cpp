struct Object_140C47960;
struct Widget_140C7C0A0;
void sub_0000000140C7C0A0(Widget_140C7C0A0* pThis);   // 0x0000000140C7C0A0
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

// Deleting destructor: destroys the object, then frees it if asked.
// 0x0000000140C47960
Object_140C47960* sub_0000000140C47960(Object_140C47960* pThis, unsigned int nFlags)
{
    sub_0000000140C7C0A0((Widget_140C7C0A0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1E0);
    }
    return pThis;
}
