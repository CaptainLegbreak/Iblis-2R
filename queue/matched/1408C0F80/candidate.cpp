// Runs a render step: updates the scene from the context (0x140957170); when the current view slot is active,
// pushes the view values to the context (0x140887BA0), draws the pass list with a fresh pool (0x14099C860) and
// tells the context's device to finish (slot 89 of its interface at +0x20, argument 0).
struct D2Pair140956170Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object140956170Strc
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    D2Pair140956170Strc tPair;          // 0x20

    D2Object140956170Strc();   // 0x0000000140956170
};

struct Tail_1409560C0
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    char pad24[0x28 - 0x24];
    short n28;                          // 0x28
    void* p30;                          // 0x30
    bool b38;                           // 0x38

    Tail_1409560C0() : p0(nullptr), b8(15), n10(0), p18(nullptr), n20(0), n28(0), p30(nullptr), b38(false) {}
};

struct Pool_1409560C0
{
    int nCount;                                 // 0x00
    D2Object140956170Strc* pItems;              // 0x08
    void* p10;                                  // 0x10
    bool b18;                                   // 0x18
    void* p20;                                  // 0x20
    void* p28;                                  // 0x28
    D2Object140956170Strc aItems[8];            // 0x30
    Tail_1409560C0 tTail;                       // 0x1B0

    Pool_1409560C0();   // 0x00000001409560C0
};

class DeviceInterface_1408C0F80
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Finish(int nFlags);        // 0x2C8
};
struct Device_1408C0F80
{
    char pad00[0x20];
    DeviceInterface_1408C0F80 tInterface;   // 0x20
};
struct Context_1408C0F80
{
    void* p00;                              // 0x00
    Device_1408C0F80* pDevice;              // 0x08
};
struct Context_140887BA0;
struct Context_14099C860;
struct ViewSlot_1408C0F80
{
    char pad000[0x68];
    bool bActive;                           // 0x68
    char pad069[0x180 - 0x69];
};
struct Object_14099C860;
struct Owner_140887BA0
{
    char pad00000[0x6800];
    ViewSlot_1408C0F80 aSlots[2];           // 0x6800
    char pad06B00[0x6BD4 - 0x6B00];
    unsigned int nSlot;                     // 0x6BD4
    char pad06BD8[0x14AC0 - 0x6BD8];
    unsigned char aScene[0x14CD0 - 0x14AC0];   // 0x14AC0
    Object_14099C860* pPasses;              // 0x14CD0
    char pad14CD8[0x25FB0 - 0x14CD8];
    unsigned char aCamera[1];               // 0x25FB0
};
// iblis: differs only the members this function touches are spelled out
void sub_0000000140887BA0(Owner_140887BA0* pOwner, Context_140887BA0* pContext);   // 0x0000000140887BA0
struct Object_14099C860
{
    void Run(Context_14099C860** ppContext, void* pName);   // 0x000000014099C860
};
// iblis: differs only the method is needed here
void sub_0000000140957170(void* pScene, void* pCamera, Context_1408C0F80** ppContext);   // 0x0000000140957170

struct Renderer_1408C0F80
{
    void* pVtbl;                            // 0x00
    Owner_140887BA0* pOwner;                // 0x08

    void Render(Context_1408C0F80** ppContext);
};

// 0x00000001408C0F80
void Renderer_1408C0F80::Render(Context_1408C0F80** ppContext)
{
    Owner_140887BA0* pOwner = this->pOwner;
    sub_0000000140957170(pOwner->aScene, pOwner->aCamera, ppContext);
    if (pOwner->aSlots[pOwner->nSlot].bActive)
    {
        sub_0000000140887BA0(pOwner, (Context_140887BA0*)*ppContext);
        Object_14099C860* pPasses = pOwner->pPasses;
        Pool_1409560C0 tPool;
        pPasses->Run((Context_14099C860**)ppContext, &tPool);
        (*ppContext)->pDevice->tInterface.Finish(0);
    }
}
