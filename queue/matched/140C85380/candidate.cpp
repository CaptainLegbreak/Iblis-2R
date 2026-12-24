extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};

extern char g_00000001418F9980[];   // 0x00000001418F9980
extern char g_00000001418FA580[];   // 0x00000001418FA580
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

void sub_000000014012E0B0();   // 0x000000014012E0B0
void sub_0000000140076790();   // 0x0000000140076790
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

struct Panel
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();
    char unk0x08[0x48];
    bool bVisible;              // 0x50
};

struct PanelList
{
    Panel** pData;
    unsigned long long nSize;
    Panel** begin() { return pData; }
    Panel** end() { return pData + nSize; }
};

struct Screen_0000000140C85380
{
    char unk0x00[0x58];
    PanelList tPanels;          // 0x58
};

void sub_0000000140C865E0(Screen_0000000140C85380* pScreen);   // 0x0000000140C865E0

// 0x0000000140C85380
void sub_0000000140C85380(Screen_0000000140C85380* pScreen)
{
    memcpy(g_00000001418F9980, g_00000001418FA580, 0x564);
    sub_000000014012E0B0();
    sub_0000000140076790();
    const int nSlot = g_PlayerIndex;
    g_0000000141D22FE1[static_cast<unsigned int>(nSlot)].bActive = 1;
    sub_00000001400E98D0(nSlot);
    if (g_0000000141DCF25F)
        sub_0000000140C865E0(pScreen);
    for (Panel* pPanel : pScreen->tPanels)
    {
        if (pPanel->bVisible)
            pPanel->Refresh();
    }
}
