struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20

struct Child_1404998A0
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

struct Object_1404998A0
{
    char aUnk00[0x58];
    Child_1404998A0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

// 0x00000001404998A0
void sub_00000001404998A0(Object_1404998A0* pThis)
{
    sub_00000001405FED20((Owner_1405FED20*)g_0000000141E076A8->group, (IObject_1405FED20*)pThis);
    Child_1404998A0** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_1404998A0** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
}
