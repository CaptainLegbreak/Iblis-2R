// iblis: std:c++17
struct RenderContext_1408DA680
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
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void SetSource(void* pSource);   // 0x238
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
    virtual void SetTarget(void* pTarget, int nIndex, int nFormat, bool bClear);   // 0x290
    virtual void SetViewport(int nIndex, void* pX, void* pY, int nUnused, int nCount);   // 0x298
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void SetState(const void* pDesc);   // 0x2F0
};

struct Device_1408DA680
{
    char a00[0x20];
    RenderContext_1408DA680 tContext;   // 0x20
};

struct Resources_1408DA680
{
    char a00000[0x1CDC8];
    void* pX;                           // 0x1CDC8
    void* pY;                           // 0x1CDD0
    int nCount;                         // 0x1CDD8
    char a1CDDC[0x04];
    void* pTarget;                      // 0x1CDE0
};
Resources_1408DA680* sub_000000014085BA30();   // 0x000000014085BA30

struct Source_1408DA680
{
    char a000[0x120];
    void* pSource;                      // 0x120
};

struct StateDesc_1408DA680
{
    int nMode;
    int nEnable;
    int n08;
    int n0C;
    int n10;
};

struct Pass_1408DA680
{
    void* p00;                          // 0x00
    Device_1408DA680* pDevice;          // 0x08
    char a10[0x04];
    unsigned char nStage;               // 0x14
};
void sub_00000001408DA4E0(Pass_1408DA680* pPass, void* pArg);   // 0x00000001408DA4E0
void sub_00000001408FDF10(Pass_1408DA680* pPass, int nMode);   // 0x00000001408FDF10

// 0x00000001408DA680
void sub_00000001408DA680(Pass_1408DA680* pThis, Source_1408DA680* pSource, void* pArg)
{
    Resources_1408DA680* pRes = sub_000000014085BA30();
    sub_00000001408DA4E0(pThis, pArg);
    pThis->nStage = 3;
    pThis->pDevice->tContext.SetSource(pSource->pSource);
    pThis->pDevice->tContext.SetTarget(pRes->pTarget, 0, 0xC, true);
    pThis->pDevice->tContext.SetViewport(0, pRes->pX, pRes->pY, 0, pRes->nCount);
    sub_00000001408FDF10(pThis, 3);
    StateDesc_1408DA680 tDesc = { 3, 1, 0, 0, 0 };
    pThis->pDevice->tContext.SetState(&tDesc);
}
