class Child_140D09760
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

struct Span_140D09760
{
    void* pData;
    unsigned long long nCount;
};
struct Object_140D09760
{
    char pad00[0x58];
    Child_140D09760** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x20];
    Span_140D09760 tFocus;                  // 0x88
};

struct Object_141EDADD0;
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs this unit's own view of the types; same registers and sizes
extern Span_140D09760 g_0000000141EDAE30;   // 0x0000000141EDAE30
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_000000014015FA50(Object_141EDADD0* pObject);   // 0x000000014015FA50
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140D09760
void sub_0000000140D09760(Object_140D09760* pObject)
{
    Child_140D09760** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140D09760** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }

    g_0000000141EDAE30 = pObject->tFocus;
    sub_000000014015FA50((Object_141EDADD0*)g_0000000141EDADD0);
    pObject->tFocus = Span_140D09760{ nullptr, 0 };
}
