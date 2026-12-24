// Re-registers the panel with the UI group, refreshes its visible children and resets its shared resource and name.
struct Owner_1405FED20;
struct IObject_1405FED20;

struct UI
{
    char aUnk00[0xD0];
    Owner_1405FED20* group;               // 0xD0
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_00000001405FED20(Owner_1405FED20* pScreen, IObject_1405FED20* pObject);   // 0x00000001405FED20
void sub_0000000140B896F0();   // 0x0000000140B896F0
struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Child_140CCD660
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

struct Object_140CCD660
{
    char aUnk00[0x58];
    Child_140CCD660** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk68[0x340 - 0x68];
    char tShared[0x10];                     // 0x340
    char tName[0x20];                       // 0x350
};

// 0x0000000140CCD660
void sub_0000000140CCD660(Object_140CCD660* pThis)
{
    sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pThis);
    Child_140CCD660** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140CCD660** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
    sub_0000000140B896F0();
    sub_00000001404881F0((SharedPtr_1404881F0*)pThis->tShared);
    ((String_1400357E0*)(pThis->tName))->assign("", 0);
}
