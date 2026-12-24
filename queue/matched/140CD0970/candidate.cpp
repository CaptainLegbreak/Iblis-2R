struct Settings_14047D030
{
    char pad0[0x122];
    unsigned short nWidth;                  // 0x122
    unsigned char nMode;                    // 0x124
};
struct Owner_140CB4170;
struct Item_140CB4170;
Item_140CB4170* sub_000000014047D030(Owner_140CB4170* pOwner);   // 0x000000014047D030
bool sub_0000000140B888E0(unsigned short nWidth, unsigned char nMode);   // 0x0000000140B888E0

struct View_140CD0970
{
    char pad0[0x57A];
    bool bHidden;                           // 0x57A
    char pad57B[0xA88 - 0x57B];
    int nLayout;                            // 0xA88

};
struct Control;
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
struct sub_0000000140649F80_Owner;
void sub_000000014064A030(sub_0000000140649F80_Owner* pThis);   // 0x000000014064A030

extern bool g_0000000141DBBECC;   // 0x0000000141DBBECC
extern int g_0000000141DBBEC8;    // 0x0000000141DBBEC8

struct Screen_140CD0970
{
    char pad0[0x230];
    View_140CD0970* pView;                  // 0x230

    void sub_0000000140CD04A0();   // 0x0000000140CD04A0
    void sub_0000000140CD0970(int nMode, bool bApply);
};

// 0x0000000140CD0970
void Screen_140CD0970::sub_0000000140CD0970(int nMode, bool bApply)
{
    if (!pView)
        return;
    Settings_14047D030* pSettings = reinterpret_cast<Settings_14047D030*>(sub_000000014047D030(reinterpret_cast<Owner_140CB4170*>(this)));
    if (sub_0000000140B888E0(pSettings->nWidth, pSettings->nMode)) {
        View_140CD0970* pShown = pView;
        if (pShown->bHidden) {
            pShown->bHidden = false;
            sub_00000001405FE7B0(reinterpret_cast<Control*>(pShown));
        }
        int nLayout;
        switch (nMode) {
        case 0: nLayout = 2; break;
        case 1: nLayout = 1; break;
        default: nLayout = 0; break;
        }
        View_140CD0970* p = pView;
        if (nLayout != p->nLayout) {
            p->nLayout = nLayout;
            sub_000000014064A030(reinterpret_cast<sub_0000000140649F80_Owner*>(p));
        }
        if (g_0000000141DBBECC) {
            if (nMode == g_0000000141DBBEC8)
                return;
        } else {
            g_0000000141DBBECC = true;
        }
        g_0000000141DBBEC8 = nMode;
        if (bApply)
            sub_0000000140CD04A0();
    } else {
        View_140CD0970* pHiddenView = pView;
        if (!pHiddenView->bHidden) {
            pHiddenView->bHidden = true;
            sub_00000001405FE710(reinterpret_cast<Control*>(pHiddenView));
        }
    }
}
