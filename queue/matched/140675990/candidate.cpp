extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Message_140675990
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Manager_140675990
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140675990* pMessage);
};

struct Owner_14065D120;
struct IObject_14065D120;
struct SelectionGroup_14065D670;
struct SelectionWidget_14065D670;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Widget
{
    char p000[0x51];
    bool visible;                          // 0x51
    char p052[0x10E];
    void* handle;                         // 0x160
};

struct Child_140675990
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();                     // 0x38
    char pad08[0x48];
    bool b50;                               // 0x50
};

struct Screen_140675990
{
    void* pVtable;                          // 0x00
    char p008[0x50];
    Child_140675990** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char p068[0x108];
    Widget* pCached;              // 0x170
    bool b178;                              // 0x178
    char p179[0x07];
    Message_140675990 tMessage;             // 0x180
};

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_0000000140675990
{
    Initializer_0000000140675990()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
void sub_000000014065D670(SelectionGroup_14065D670* pGroup, SelectionWidget_14065D670* pActive, SelectionWidget_14065D670* pRelated);   // 0x000000014065D670
void sub_000000014065CCD0(void* p, bool b);   // 0x000000014065CCD0
void sub_000000014015FA50(void* p);   // 0x000000014015FA50
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern int g_0000000141EDADD0;   // 0x0000000141EDADD0

// Screen closing: sends its pending message, hands the screen to the UI owner, makes its cached widget the owner's
// selection, drops one reference on the shared slots, restores the cursor when in game, then calls slot 7 of each
// enabled child.
// 0x0000000140675990
void sub_0000000140675990(Screen_140675990* pScreen)
{
    if (pScreen->tMessage.pData && pScreen->tMessage.nSize)
    {
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140675990*>(g_0000000141EF6910)->Send(&pScreen->tMessage);
    }
    sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pScreen);
    Widget* pChild = pScreen->pCached;
    if (pChild)
    {
        if (pChild->visible)
        {
            Owner_14065D120* pOwner = g_0000000141EF6910->group;
            void* pContext = pChild->handle;
            if (!pContext)
                pContext = ((void*)sub_000000014066E520((Screen_14066E520*)pChild));
            pChild->handle = pContext;
            sub_000000014065D670((SelectionGroup_14065D670*)((char*)pOwner + 0x180), (SelectionWidget_14065D670*)pChild, (SelectionWidget_14065D670*)pContext);
            *(Widget**)((char*)pOwner + 0x198) = pChild;
        }
        pScreen->pCached = nullptr;
    }
    static Initializer_0000000140675990 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    if (g_0000000141EBE4B7 && pScreen->b178)
    {
        g_0000000141EDADCD = 1;
        sub_000000014015FA50((*(void**)&g_0000000141EDADD0));
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
        pScreen->b178 = false;
    }
    Child_140675990** pBegin = pScreen->pChildren;
    Child_140675990** pEnd = pBegin + pScreen->nChildren;
    for (Child_140675990** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
