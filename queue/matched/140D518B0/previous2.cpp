// Re-registers the panel with the UI group, refreshes its visible children and resets its shared resource and name.
struct Owner_14065D120;
struct IObject_14065D120;

struct UI
{
    char aUnk00[0xD0];
    Owner_14065D120* group;               // 0xD0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014065D120(Owner_14065D120* pScreen, IObject_14065D120* pObject);   // 0x000000014065D120
void sub_0000000140C04170();   // 0x0000000140C04170
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Child_140D518B0
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6();
    virtual void Refresh();                 // +0x38
    char aUnk08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

struct Object_140D518B0
{
    char aUnk00[0x58];
    Child_140D518B0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk68[0x340 - 0x68];
    char tShared[0x10];                     // 0x340
    char tName[0x20];                       // 0x350
};

// 0x0000000140D518B0
void sub_0000000140D518B0(Object_140D518B0* pThis)
{
    sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pThis);
    Child_140D518B0** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_140D518B0** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
        {
            (*ppChild)->Refresh();
        }
    }
    sub_0000000140C04170();
    sub_00000001404D4910((SharedPtr_1404D4910*)pThis->tShared);
    sub_0000000140069E00(pThis->tName, g_00000001415F6C40, 0);
}
