struct D2Pair1408E3440Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object1408E3440Strc
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    D2Pair1408E3440Strc tPair;          // 0x20

    D2Object1408E3440Strc();   // 0x00000001408E3440
};

struct Tail_1408E3390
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

    Tail_1408E3390() : p0(nullptr), b8(15), n10(0), p18(nullptr), n20(0), n28(0), p30(nullptr), b38(false) {}
};

struct Pool_1408E3390
{
    int nCount;                                 // 0x00
    D2Object1408E3440Strc* pItems;              // 0x08
    void* p10;                                  // 0x10
    bool b18;                                   // 0x18
    void* p20;                                  // 0x20
    void* p28;                                  // 0x28
    D2Object1408E3440Strc aItems[8];            // 0x30
    Tail_1408E3390 tTail;                       // 0x1B0

    Pool_1408E3390();   // 0x00000001408E3390
};

struct Commands_14092C1F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Begin(void* pName);            // 0x218
    virtual void End();                         // 0x220
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Bind(int nTag, void* pValue);  // 0x240
};
struct Device_14092C1F0
{
    char pad00[0x20];
    Commands_14092C1F0 tCommands;               // 0x20
};
struct Context_14092C1F0
{
    void* p00;                                  // 0x00
    Device_14092C1F0* pDevice;                  // 0x08
};
struct Entry_14092C1F0
{
    char pad[0x18];
};
void sub_0000000140869180(Context_14092C1F0* pContext, void* pData, Entry_14092C1F0* pEntry);   // 0x0000000140869180


struct Handle_14090DBF0
{
    char pad00[0x08];
    void* pId;                                  // 0x08
};
struct Pass_14092C1F0
{
    char pad00[0x18];
    void* pData;                                // 0x18
    void* pTexture;                             // 0x20
    Entry_14092C1F0* pEntry;                    // 0x28
    Handle_14090DBF0* pSource;                  // 0x30
    Handle_14090DBF0* pTarget;                  // 0x38

    void sub_000000014092C1F0(void* pUnused, Context_14092C1F0** ppContext);
};
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Context_14092C1F0** ppContext, unsigned char nState);   // 0x000000014090DBF0
// iblis: differs the state is a number here, and this unit's own view of the scene
struct Owner_140816800;
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_0000000140816800(Owner_140816800* pOwner, Context_14092C1F0* pContext);   // 0x0000000140816800
// iblis: differs this unit's own type for the same context
// The colors that a target is cleared with, for each frame.
struct Clear_14092C1F0
{
    D2Pair1408E3440Strc tColor;                 // 0x00
    char pad10[0xD0];
};
extern Clear_14092C1F0 g_0000000141C1C508[];   // 0x0000000141C1C508
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0

inline void AddTarget(Pool_1408E3390& tPool, void* const& pId, const D2Pair1408E3440Strc& tColor)
{
    void* const pId_ = pId;
    D2Object1408E3440Strc& tItem = tPool.aItems[(unsigned int)tPool.nCount++];
    unsigned char* const pLoad = (unsigned char*)&tItem.n10; tItem.p0 = pId_; pLoad[0] = 2; tItem.tPair = tColor; pLoad[1] = pLoad[1] != 2 ? 1 : 3;
}
inline void Prepare(Context_14092C1F0* pContext) { sub_0000000140816800((Owner_140816800*)sub_00000001407EA880(), pContext); }
inline void Draw(Context_14092C1F0* pContext, Pool_1408E3390* pPool, void* pData, Entry_14092C1F0* pEntry)
{
    sub_0000000140816800((Owner_140816800*)sub_00000001407EA880(), pContext);
    pContext->pDevice->tCommands.Begin(pPool);
    sub_0000000140869180(pContext, pData, pEntry);
    pContext->pDevice->tCommands.End();
}
inline void Draw(Context_14092C1F0& tContext, Pool_1408E3390& tPool, void* pData, Entry_14092C1F0& tEntry)
{
    sub_0000000140816800((Owner_140816800*)sub_00000001407EA880(), &tContext);
    tContext.pDevice->tCommands.Begin(&tPool);
    sub_0000000140869180(&tContext, pData, &tEntry);
    tContext.pDevice->tCommands.End();
}
// Draws a full-screen pass from one image into another, which is cleared first.
// 0x000000014092C1F0
void Pass_14092C1F0::sub_000000014092C1F0(void* pUnused, Context_14092C1F0** ppContext)
{
    sub_000000014090DBF0(pTarget, ppContext, 9);
    sub_000000014090DBF0(pSource, ppContext, 1);
    Pool_1408E3390 tPool;
    AddTarget(tPool, pTarget->pId, g_0000000141C1C508[g_0000000141C1C7A0].tColor);
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    (*ppContext)->pDevice->tCommands.Bind(10, pTexture);
    Entry_14092C1F0* const pEntry_ = pEntry; void* const pData_ = pData; Context_14092C1F0* const pContext = *ppContext;
    Owner_140816800* const pOwner = (Owner_140816800*)sub_00000001407EA880(); sub_0000000140816800(pOwner, pContext);
    pContext->pDevice->tCommands.Begin(&tPool);
    sub_0000000140869180(pContext, pData_, pEntry_);
    pContext->pDevice->tCommands.End();
    sub_000000014090DBF0(pSource, ppContext, 9);
    sub_000000014090DBF0(pTarget, ppContext, 1);
}
