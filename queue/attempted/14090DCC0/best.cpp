// A texture description as the device reports it.
struct TextureDesc_14090DCC0
{
    unsigned char nType = 2;   // 0x00
    int nFormat = 9;   // 0x04
    unsigned short nUsage = 0x1F;   // 0x08
    unsigned char bFlag0A = 0;   // 0x0A
    unsigned long long nUnknown0C;   // 0x0C (left unset)
    int nWidth = 0;   // 0x14
    int nHeight = 0;   // 0x18
    int nDepth = 1;   // 0x1C
    int nMips = 1;   // 0x20
    int nLayers = 1;   // 0x24
    unsigned char bFlag28 = 0;   // 0x28
    int aZero2C[4] = {};   // 0x2C
    unsigned short nZero3C = 0;   // 0x3C
    unsigned char bZero3E = 0;   // 0x3E
};

struct Result_14090DCC0
{
    bool bFailed;   // 0x00
    char aPad[0xF];   // 0x01
};

struct Request_14090DCC0
{
    unsigned long long hResource;   // 0x00
    int nPad08;   // 0x08
    int nMip;   // 0x0C
};

struct Size2_14090DCC0
{
    int x;   // 0x00
    int y;   // 0x04
};

struct Device_14090DCC0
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
    virtual void Describe(unsigned long long hResource, TextureDesc_14090DCC0* pDesc);   // 0x50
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
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual Result_14090DCC0 CreateView1(const Request_14090DCC0& tRequest, void* pOut);   // 0x378
    virtual Result_14090DCC0 CreateView4(const Request_14090DCC0& tRequest, void* pOut);   // 0x380
    virtual Result_14090DCC0 CreateView2(const Request_14090DCC0& tRequest, void* pOut);   // 0x388
};

struct Views_14090DCC0
{
    char aView00[8];   // 0x00
    char aView08[8];   // 0x08
    char aView10[8];   // 0x10
    Size2_14090DCC0 tSize;   // 0x18
    int nDepth;   // 0x20
};

static inline int MipExtent_14090DCC0(int n, int nMip)
{
    n >>= nMip;
    return n > 1 ? n : 1;
}

// Reads the resource's size at the requested mip and creates the views that nFlags asks for, stopping at the first failure.
// 0x000000014090DCC0
void sub_000000014090DCC0(Views_14090DCC0* pViews, Device_14090DCC0* pDevice, const Request_14090DCC0* pRequest, unsigned int nFlags)
{
    TextureDesc_14090DCC0 tDesc;
    pDevice->Describe(pRequest->hResource, &tDesc);
    int nMip = pRequest->nMip;
    Size2_14090DCC0 tSize = *reinterpret_cast<Size2_14090DCC0*>(&tDesc.nWidth);
    tSize.x = MipExtent_14090DCC0(tSize.x, nMip);
    tSize.y = MipExtent_14090DCC0(tSize.y, nMip);
    pViews->tSize = tSize;
    pViews->nDepth = MipExtent_14090DCC0(tDesc.nDepth, nMip);
    if (nFlags & 1)
    {
        if (pDevice->CreateView1(*pRequest, pViews->aView08).bFailed)
            return;
    }
    if (nFlags & 4)
    {
        if (pDevice->CreateView4(*pRequest, pViews->aView00).bFailed)
            return;
    }
    if (nFlags & 2)
    {
        pDevice->CreateView2(*pRequest, pViews->aView10);
    }
}
