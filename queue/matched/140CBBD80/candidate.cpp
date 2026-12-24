void sub_0000000140CBBDF0(void* pObject);   // 0x0000000140CBBDF0
struct Base_140618770
{
    ~Base_140618770();   // 0x0000000140603E40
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
// 0x0000000140CBBD80
char* sub_0000000140CBBD80(char* pThis, unsigned int nFlags)
{
    sub_0000000140CBBDF0(pThis + 0x560);
    reinterpret_cast<Base_140618770*>(pThis)->~Base_140618770();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x728);
    }
    return pThis;
}
