extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Message_1406060E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Manager_1406060E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_1406060E0* pMessage);
};

struct Owner_1405FED20;
struct IObject_1405FED20;
struct SelectionGroup_1405EDCB0;
struct SelectionWidget_1405EDCB0;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Widget
{
    char p000[0x51];
    bool visible;                          // 0x51
    char p052[0x10E];
    void* handle;                         // 0x160
};

struct Child_1406060E0
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();                     // 0x38
    char pad08[0x48];
    bool b50;                               // 0x50
};

struct Screen_1406060E0
{
    void* pVtable;                          // 0x00
    char p008[0x50];
    Child_1406060E0** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char p068[0x108];
    Widget* pCached;              // 0x170
    bool b178;                              // 0x178
    char p179[0x07];
    Message_1406060E0 tMessage;             // 0x180
};

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_00000001406060E0
{
    Initializer_00000001406060E0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0* pGroup, SelectionWidget_1405EDCB0* pActive, SelectionWidget_1405EDCB0* pRelated);   // 0x00000001405EDCB0
void sub_00000001405ED370(void* p, bool b);   // 0x00000001405ED370
void sub_0000000140133DD0(void* p);   // 0x0000000140133DD0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30

// Screen closing: sends its pending message, hands the screen to the UI owner, makes its cached widget the owner's
// selection, drops one reference on the shared slots, restores the cursor when in game, then calls slot 7 of each
// enabled child.
// 0x00000001406060E0
void sub_00000001406060E0(Screen_1406060E0* pScreen)
{
    if (pScreen->tMessage.pData && pScreen->tMessage.nSize)
    {
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1406060E0*>(g_0000000141E076A8)->Send(&pScreen->tMessage);
    }
    sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pScreen);
    Widget* pChild = pScreen->pCached;
    if (pChild)
    {
        if (pChild->visible)
        {
            Owner_1405FED20* pOwner = g_0000000141E076A8->group;
            void* pContext = pChild->handle;
            if (!pContext)
                pContext = ((void*)sub_00000001405FEBE0((Screen_1405FEBE0*)pChild));
            pChild->handle = pContext;
            sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)((char*)pOwner + 0x180), (SelectionWidget_1405EDCB0*)pChild, (SelectionWidget_1405EDCB0*)pContext);
            *(Widget**)((char*)pOwner + 0x198) = pChild;
        }
        pScreen->pCached = nullptr;
    }
    static Initializer_00000001406060E0 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    if (g_0000000141DCF25F && pScreen->b178)
    {
        g_0000000141DEBB2D = 1;
        sub_0000000140133DD0((*(void**)&g_0000000141DEBB30));
        sub_00000001405ED370(g_0000000141E076A8->group, true);
        pScreen->b178 = false;
    }
    Child_1406060E0** pBegin = pScreen->pChildren;
    Child_1406060E0** pEnd = pBegin + pScreen->nChildren;
    for (Child_1406060E0** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
