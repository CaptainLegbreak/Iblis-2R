extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};

extern char g_00000001419E89E0[];   // 0x00000001419E89E0
extern char g_00000001419E95F0[];   // 0x00000001419E95F0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

void sub_00000001401590D0();   // 0x00000001401590D0
void sub_0000000140083290();   // 0x0000000140083290
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0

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

struct Screen_0000000140D07810
{
    char unk0x00[0x58];
    PanelList tPanels;          // 0x58
};

void sub_0000000140D08A70(Screen_0000000140D07810* pScreen);   // 0x0000000140D08A70

// 0x0000000140D07810
void sub_0000000140D07810(Screen_0000000140D07810* pScreen)
{
    memcpy(g_00000001419E89E0, g_00000001419E95F0, 0x564);
    sub_00000001401590D0();
    sub_0000000140083290();
    const int nSlot = g_PlayerIndex;
    g_0000000141E12221[static_cast<unsigned int>(nSlot)].bActive = 1;
    sub_00000001401073B0(nSlot);
    if (g_0000000141EBE4B7)
        sub_0000000140D08A70(pScreen);
    for (Panel* pPanel : pScreen->tPanels)
    {
        if (pPanel->bVisible)
            pPanel->Refresh();
    }
}
