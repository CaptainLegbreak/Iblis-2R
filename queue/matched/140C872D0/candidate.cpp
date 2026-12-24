class Child_140C872D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update();

    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Span_140C872D0
{
    void* pData;
    unsigned long long nCount;
};
struct Object_140C872D0
{
    char pad00[0x58];
    Child_140C872D0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x20];
    Span_140C872D0 tFocus;                  // 0x88
};

struct Object_141DEBB30;
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern Span_140C872D0 g_0000000141DEBB90;   // 0x0000000141DEBB90
void sub_0000000140133DD0(Object_141DEBB30* pObject);   // 0x0000000140133DD0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140C872D0
void sub_0000000140C872D0(Object_140C872D0* pObject)
{
    Child_140C872D0** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140C872D0** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }

    g_0000000141DEBB90 = pObject->tFocus;
    sub_0000000140133DD0((Object_141DEBB30*)(*(void**)&g_0000000141DEBB30));
    pObject->tFocus = Span_140C872D0{ nullptr, 0 };
}
