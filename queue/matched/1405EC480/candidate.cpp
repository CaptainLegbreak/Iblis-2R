// 0x00000001405EC480  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Object_1405EC480
{
    const void* pVtbl;
};
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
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
extern const char g_0000000141650D20[];   // 0x0000000141650D20

// 0x00000001405EC480
Object_1405EC480* sub_00000001405EC480(Object_1405EC480* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141650D20;
    ((Widget_1405FEA90*)((char*)pThis))->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1b0);
    }
    return pThis;
}
