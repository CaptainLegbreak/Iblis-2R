extern int g_0000000141DEBE7C;   // 0x0000000141DEBE7C
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140141E90();   // 0x0000000140141E90
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; callers test it

struct Child_140C83D20
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2();
    virtual void Update();                  // +0x18
    char aUnk08[0x51 - 0x08];
    bool bActive;                           // 0x51
};

struct Object_140C83D20
{
    char aUnk00[0x51];
    bool bActive;                           // 0x51
    char aUnk52[0x58 - 0x52];
    Child_140C83D20** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x0000000140C83D20
void sub_0000000140C83D20(Object_140C83D20* pThis)
{
    if (g_0000000141DEBE7C && !sub_00000001407B2D20(sub_0000000140141E90()))
    {
        return;
    }
    if (!pThis->bActive)
    {
        return;
    }
    Child_140C83D20** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140C83D20** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
        {
            (*ppChild)->Update();
        }
    }
}
