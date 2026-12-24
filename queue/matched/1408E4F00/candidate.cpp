struct Rect_1408E4F00
{
    int x;   // 0x00
    int y;   // 0x04
    int w;   // 0x08
    int h;   // 0x0C

    bool operator==(const Rect_1408E4F00& o) const { return x == o.x && y == o.y && w == o.w && h == o.h; }
};

struct Rasterizer_1408E4F00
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
    virtual void SetScissor(const Rect_1408E4F00* pRect);   // 0x2C0
};

struct Device_1408E4F00
{
    char aPad00[0x20];
    Rasterizer_1408E4F00 tRasterizer;   // 0x20
};

struct Queue_1408E4F00
{
    char aPad00[8];
    Device_1408E4F00* pDevice;   // 0x08
};

struct Command_1408E4F00
{
    Queue_1408E4F00* pQueue;   // 0x00
};

struct Pass_1408E4F00
{
    char aPad00[0x34];
    Rect_1408E4F00 tScissor;   // 0x34
};

struct State_1408E4F00
{
    char aPad00[0x188];
    Rect_1408E4F00 tDefaultScissor;   // 0x188
    Rect_1408E4F00 tScissor;   // 0x198

    bool Set(const Rect_1408E4F00& tRect, Command_1408E4F00* pCommand)
    {
        if (tRect == tScissor)
            return true;
        tScissor = tRect;
        pCommand->pQueue->pDevice->tRasterizer.SetScissor(&tRect);
        return true;
    }

    bool ApplyScissor(const Pass_1408E4F00* pPass, Command_1408E4F00* pCommand, int nWidth, int nHeight);
};

// Sets the scissor for the pass: its own rect, else the default rect, else the full target; an explicit rect with no
// area fails. The device is only told when the rect changes.
// 0x00000001408E4F00
bool State_1408E4F00::ApplyScissor(const Pass_1408E4F00* pPass, Command_1408E4F00* pCommand, int nWidth, int nHeight)
{
    if (pPass->tScissor.x == 0 && pPass->tScissor.y == 0 && pPass->tScissor.w == 0 && pPass->tScissor.h == 0)
    {
        if (tDefaultScissor.x == 0 && tDefaultScissor.y == 0 && tDefaultScissor.w == 0 && tDefaultScissor.h == 0)
        {
            Rect_1408E4F00 tRect;
            tRect.x = 0;
            tRect.y = 0;
            tRect.w = nWidth;
            tRect.h = nHeight;
            return Set(tRect, pCommand);
        }
        else
        {
            return Set(tDefaultScissor, pCommand);
        }
    }
    else
    {
        if (pPass->tScissor.w == 0 || pPass->tScissor.h == 0)
            return false;
        return Set(pPass->tScissor, pCommand);
    }
}
