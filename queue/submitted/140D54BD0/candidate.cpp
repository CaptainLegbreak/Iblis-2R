struct Settings_1404C9460
{
    char pad0[0x122];
    unsigned short nWidth;                  // 0x122
    unsigned char nMode;                    // 0x124
};
struct Owner_140D37580;
struct Item_140D37580;
Item_140D37580* sub_00000001404C9460(Owner_140D37580* pOwner);   // 0x00000001404C9460
bool sub_0000000140C034C0(unsigned short nWidth, unsigned char nMode);   // 0x0000000140C034C0

struct View_140D54BD0
{
    char pad0[0x57A];
    bool bHidden;                           // 0x57A
    char pad57B[0xA88 - 0x57B];
    int nLayout;                            // 0xA88

};
struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
struct sub_00000001406B9730_Owner;
void sub_00000001406B97E0(sub_00000001406B9730_Owner* pThis);   // 0x00000001406B97E0

extern bool g_0000000141EAB2A4;   // 0x0000000141EAB2A4
extern int g_0000000141EAB2A0;    // 0x0000000141EAB2A0

struct Screen_140D54BD0
{
    char pad0[0x230];
    View_140D54BD0* pView;                  // 0x230

    void sub_0000000140D54700();   // 0x0000000140D54700
    void sub_0000000140D54BD0(int nMode, bool bApply);
};

// 0x0000000140D54BD0
void Screen_140D54BD0::sub_0000000140D54BD0(int nMode, bool bApply)
{
    if (!pView)
        return;
    Settings_1404C9460* pSettings = reinterpret_cast<Settings_1404C9460*>(sub_00000001404C9460(reinterpret_cast<Owner_140D37580*>(this)));
    if (sub_0000000140C034C0(pSettings->nWidth, pSettings->nMode)) {
        View_140D54BD0* pShown = pView;
        if (pShown->bHidden) {
            pShown->bHidden = false;
            sub_000000014066E0F0(reinterpret_cast<Control*>(pShown));
        }
        int nLayout;
        switch (nMode) {
        case 0: nLayout = 2; break;
        case 1: nLayout = 1; break;
        default: nLayout = 0; break;
        }
        View_140D54BD0* p = pView;
        if (nLayout != p->nLayout) {
            p->nLayout = nLayout;
            sub_00000001406B97E0(reinterpret_cast<sub_00000001406B9730_Owner*>(p));
        }
        if (g_0000000141EAB2A4) {
            if (nMode == g_0000000141EAB2A0)
                return;
        } else {
            g_0000000141EAB2A4 = true;
        }
        g_0000000141EAB2A0 = nMode;
        if (bApply)
            sub_0000000140D54700();
    } else {
        View_140D54BD0* pHiddenView = pView;
        if (!pHiddenView->bHidden) {
            pHiddenView->bHidden = true;
            sub_000000014066E050(reinterpret_cast<Control*>(pHiddenView));
        }
    }
}
