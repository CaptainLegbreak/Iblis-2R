struct Item_140527BB0
{
    void* pValue;                             // 0x00
};

struct View_140527BB0
{
    virtual void Unknown000();
    // slots 1..41
    virtual void Unknown008(); virtual void Unknown010(); virtual void Unknown018(); virtual void Unknown020();
    virtual void Unknown028(); virtual void Unknown030(); virtual void Unknown038(); virtual void Unknown040();
    virtual void Unknown048(); virtual void Unknown050(); virtual void Unknown058(); virtual void Unknown060();
    virtual void Unknown068(); virtual void Unknown070(); virtual void Unknown078(); virtual void Unknown080();
    virtual void Unknown088(); virtual void Unknown090(); virtual void Unknown098(); virtual void Unknown0A0();
    virtual void Unknown0A8(); virtual void Unknown0B0(); virtual void Unknown0B8(); virtual void Unknown0C0();
    virtual void Unknown0C8(); virtual void Unknown0D0(); virtual void Unknown0D8(); virtual void Unknown0E0();
    virtual void Unknown0E8(); virtual void Unknown0F0(); virtual void Unknown0F8(); virtual void Unknown100();
    virtual void Unknown108(); virtual void Unknown110(); virtual void Unknown118(); virtual void Unknown120();
    virtual void Unknown128(); virtual void Unknown130(); virtual void Unknown138(); virtual void Unknown140();
    virtual void Unknown148();
    virtual void Show(void* pValue, unsigned char nLayer, bool bVisible, int nIndex);   // 0x150
    virtual void Unknown158(); virtual void Unknown160(); virtual void Unknown168(); virtual void Unknown170();
    virtual void Unknown178(); virtual void Unknown180(); virtual void Unknown188(); virtual void Unknown190();
    virtual void Unknown198(); virtual void Unknown1A0(); virtual void Unknown1A8(); virtual void Unknown1B0();
    virtual void Unknown1B8(); virtual void Unknown1C0(); virtual void Unknown1C8(); virtual void Unknown1D0();
    virtual void Unknown1D8(); virtual void Unknown1E0(); virtual void Unknown1E8(); virtual void Unknown1F0();
    virtual void Unknown1F8(); virtual void Unknown200(); virtual void Unknown208(); virtual void Unknown210();
    virtual void Unknown218();
    virtual void Refresh();   // 0x220
};

struct Panel_140527BB0
{
    char aUnknown00[0x20];
    View_140527BB0 tView;                     // 0x20
};

struct Screen_140527BB0
{
    void* pUnknown00;                         // 0x00
    Panel_140527BB0* pPanel;                  // 0x08
};

struct alignas(16) Range_140527BB0
{
    void* pFirst;
    void* pSecond;
};

struct Unused_140527BB0
{
};

extern Item_140527BB0* g_0000000141E15E48;   // 0x0000000141E15E48
Screen_140527BB0* sub_0000000140520050();   // 0x0000000140520050
void sub_0000000140522C60(Screen_140527BB0* pScreen, Item_140527BB0* pItem, int nUnused, Range_140527BB0* pRange);   // 0x0000000140522C60

// Shows the pending item on the screen's view and hands it on, clearing it.
// 0x0000000140527BB0
void sub_0000000140527BB0()
{
    if (!g_0000000141E15E48)
        return;
    Screen_140527BB0* pScreen = sub_0000000140520050();
    Item_140527BB0* pItem = g_0000000141E15E48;
    g_0000000141E15E48 = 0;
    pScreen->pPanel->tView.Show(pItem->pValue, 9, true, -1);
    pScreen->pPanel->tView.Refresh();
    int nUnused;
    Range_140527BB0 tRange = {};
    sub_0000000140522C60(pScreen, pItem, nUnused, &tRange);
}
