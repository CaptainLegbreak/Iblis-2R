struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_00000001405FED20(void* pScreen, void* pObject);   // 0x00000001405FED20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Child_140CCA780
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};


struct Screen_140CCAFE0
{
    void ShowHeader(bool bShow);   // 0x0000000140CCAFE0
    char aUnk00[0x58];
    Child_140CCA780** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x0000000140CCA780
void sub_0000000140CCA780(Screen_140CCAFE0* pThis)
{
    pThis->ShowHeader(true);
    sub_00000001405FED20(g_0000000141E076A8->group, pThis);
    Child_140CCA780** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140CCA780** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
}
