struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014065D120(void* pScreen, void* pObject);   // 0x000000014065D120
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Child_140D4E500
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

void sub_0000000140D4ED70(struct Object_140D4E500* pThis, bool bValue);   // 0x0000000140D4ED70

struct Object_140D4E500
{
    char aUnk00[0x58];
    Child_140D4E500** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x0000000140D4E500
void sub_0000000140D4E500(Object_140D4E500* pThis)
{
    sub_0000000140D4ED70(pThis, true);
    sub_000000014065D120(g_0000000141EF6910->group, pThis);
    Child_140D4E500** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140D4E500** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
}
