struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120

struct Child_1404E5FE0
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

struct Object_1404E5FE0
{
    char aUnk00[0x58];
    Child_1404E5FE0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x00000001404E5FE0
void sub_00000001404E5FE0(Object_1404E5FE0* pThis)
{
    sub_000000014065D120((Owner_14065D120*)g_0000000141EF6910->group, (IObject_14065D120*)pThis);
    Child_1404E5FE0** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_1404E5FE0** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
}
