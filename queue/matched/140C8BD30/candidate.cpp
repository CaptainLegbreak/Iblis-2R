struct Tree;
void sub_00000001400E8000(Tree* pMember);   // 0x00000001400E8000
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

// Deleting destructor: destroys the two members and the base, then frees the object if asked.
// 0x0000000140C8BD30
char* sub_0000000140C8BD30(char* pThis, unsigned int nFlags)
{
    sub_00000001400E8000((Tree*)(pThis + 0x1B8));
    sub_00000001400E8000((Tree*)(pThis + 0x188));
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
