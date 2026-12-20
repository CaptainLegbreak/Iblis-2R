extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170630();   // 0x0000000140170630
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; callers test it

struct Child_140D060C0
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2();
    virtual void Update();                  // +0x18
    char aUnk08[0x51 - 0x08];
    bool bActive;                           // 0x51
};

struct Object_140D060C0
{
    char aUnk00[0x51];
    bool bActive;                           // 0x51
    char aUnk52[0x58 - 0x52];
    Child_140D060C0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x0000000140D060C0
void sub_0000000140D060C0(Object_140D060C0* pThis)
{
    if (g_0000000141EDB0E4 && !sub_0000000140823E40(sub_0000000140170630()))
    {
        return;
    }
    if (!pThis->bActive)
    {
        return;
    }
    Child_140D060C0** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140D060C0** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
        {
            (*ppChild)->Update();
        }
    }
}
