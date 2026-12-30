// Resets the panel's layout: picks the width and the area for the enabled or disabled UI mode, restores the saved
// rectangle, marks it dirty, clears the HD-only flag outside HD mode, notifies the child, and restores the frame.
struct Obj_1405E6300 { char pad[0xB9]; bool bEnabled; };
static Obj_1405E6300* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
static bool g_0000000141DCF25F;   // 0x0000000141DCF25F

// The verified 0x1405E6300 body, inlined here.
inline bool sub_00000001405E6300()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

struct Rect16_140612ED0
{
    float a[4];
};

struct Layout_140612ED0
{
    Rect16_140612ED0 tArea; Rect16_140612ED0 tFrame; float a20[2];
};

struct Child_140612ED0
{
    virtual void Slot0();
    virtual void Refresh();
};

#pragma pack(push, 4)
struct Panel_140612ED0
{
    char unk0x000[0x459];
    bool b459;                              // 0x459
    char unk0x45A[0x588 - 0x45A];
    bool b588;                              // 0x588
    char unk0x589[0x630 - 0x589];
    Layout_140612ED0 tSavedLayout;          // 0x630
    char unk0x658[0x660 - 0x658];
    Rect16_140612ED0 tSavedFrame;           // 0x660
    char unk0x670[0x6A8 - 0x670];
    Layout_140612ED0 tLayout;               // 0x6A8
    char unk0x6D0[0x70C - 0x6D0];
    Rect16_140612ED0 tFrame;                // 0x70C
    char unk0x71C[0x73C - 0x71C];
    Rect16_140612ED0 tArea;                 // 0x73C
    int nWidth;                             // 0x74C
    char unk0x750[0x758 - 0x750];
    int nEnabledWidth;                      // 0x758
    Rect16_140612ED0 tEnabledArea;          // 0x75C
    int nDisabledWidth;                     // 0x76C
    Rect16_140612ED0 tDisabledArea;         // 0x770
    char unk0x780[0x788 - 0x780];
    Child_140612ED0 tChild;                 // 0x788
    char unk0x790[0x7DA - 0x790];
    bool bDirty;                            // 0x7DA

    void ResetLayout();
    __forceinline void SetDirty() { bDirty = true; }
    __forceinline void SetLayout(const Layout_140612ED0& t) { tLayout = t; bDirty = true; }
    __forceinline void SetLayout2(const Layout_140612ED0& t) { bDirty = true; tLayout = t; }
};
#pragma pack(pop)

// 0x0000000140612ED0
void Panel_140612ED0::ResetLayout()
{
    nWidth = sub_00000001405E6300() ? nEnabledWidth : nDisabledWidth;
    tArea = sub_00000001405E6300() ? tEnabledArea : tDisabledArea;
    tLayout = tSavedLayout; bDirty = true;
    if (b588 && !g_0000000141DCF25F)
        b459 = false;
    tChild.Refresh();
    tFrame = tSavedFrame;
}
