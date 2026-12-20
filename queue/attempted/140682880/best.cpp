// Resets the panel's layout: picks the width and the area for the enabled or disabled UI mode, restores the saved
// rectangle, marks it dirty, clears the HD-only flag outside HD mode, notifies the child, and restores the frame.
struct Obj_140655C30 { char pad[0xB9]; bool bEnabled; };
extern Obj_140655C30* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

// The verified 0x140655C30 body, inlined here.
inline bool sub_0000000140655C30()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

struct Rect16_140682880
{
    float a[4];
};

struct Layout_140682880
{
    Rect16_140682880 tArea;                 // 0x00
    Rect16_140682880 tFrame;                // 0x10
    float a20[2];                           // 0x20
};

struct Child_140682880
{
    virtual void Slot0();
    virtual void Refresh();
};

#pragma pack(push, 4)
struct Panel_140682880
{
    char unk0x000[0x459];
    bool b459;                              // 0x459
    char unk0x45A[0x588 - 0x45A];
    bool b588;                              // 0x588
    char unk0x589[0x630 - 0x589];
    Layout_140682880 tSavedLayout;          // 0x630
    char unk0x658[0x660 - 0x658];
    Rect16_140682880 tSavedFrame;           // 0x660
    char unk0x670[0x6A8 - 0x670];
    Layout_140682880 tLayout;               // 0x6A8
    char unk0x6D0[0x70C - 0x6D0];
    Rect16_140682880 tFrame;                // 0x70C
    char unk0x71C[0x73C - 0x71C];
    Rect16_140682880 tArea;                 // 0x73C
    int nWidth;                             // 0x74C
    char unk0x750[0x758 - 0x750];
    int nEnabledWidth;                      // 0x758
    Rect16_140682880 tEnabledArea;          // 0x75C
    int nDisabledWidth;                     // 0x76C
    Rect16_140682880 tDisabledArea;         // 0x770
    char unk0x780[0x788 - 0x780];
    Child_140682880 tChild;                 // 0x788
    char unk0x790[0x7DA - 0x790];
    bool bDirty;                            // 0x7DA

    void ResetLayout();
};
#pragma pack(pop)

// 0x0000000140682880
void Panel_140682880::ResetLayout()
{
    nWidth = sub_0000000140655C30() ? nEnabledWidth : nDisabledWidth;
    tArea = sub_0000000140655C30() ? tEnabledArea : tDisabledArea;
    tLayout = tSavedLayout;
    bDirty = true;
    if (b588 && !g_0000000141EBE4B7)
        b459 = false;
    tChild.Refresh();
    tFrame = tSavedFrame;
}
