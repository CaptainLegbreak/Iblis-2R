struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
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

// Deleting destructor: destroys the member and the base, then frees the object if asked.
// 0x0000000140C4CAA0
char* sub_0000000140C4CAA0(char* pThis, unsigned int nFlags)
{
    sub_000000014088F1C0((Map_14088F1C0*)(pThis + 0x1C0));
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1E0);
    }
    return pThis;
}
