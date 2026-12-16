struct Rect_140A057E0
{
    int nLeft;                                  // 0x00
    int nTop;                                   // 0x04
    int nRight;                                 // 0x08
    int nBottom;                                // 0x0C
};

struct Info_140A057E0
{
    char pad0x00[0x78];
    int nType;                                  // 0x78
};

struct Owner_140A057E0
{
    char pad0x00[0x90];
    Info_140A057E0* pInfo;                      // 0x90
};

struct State_140A057E0
{
    char pad0x00[0x371];
    bool b371;                                  // 0x371
    char pad0x372[0x04];
    bool b376;                                  // 0x376
};

struct Panel_140A057E0
{
    Owner_140A057E0* pOwner;                    // 0x00
    char pad0x08[0x30];
    int n38;                                    // 0x38
    char pad0x3C[0x08];
    int n44;                                    // 0x44
    int n48;                                    // 0x48
    int n4C;                                    // 0x4C
    char pad0x50[0x08];
    Rect_140A057E0 tRect;                       // 0x58
    char pad0x68[0x80];
    State_140A057E0* pState;                    // 0xE8
    char pad0xF0[0x18];
    int n108;                                   // 0x108
    int n10C;                                   // 0x10C
    Rect_140A057E0 tInner;                      // 0x110
};

// Lays out the panel rect and its inner margins (centred half-width offset for type-40 owners in the right state).
// 0x0000000140A057E0
void sub_0000000140A057E0(Panel_140A057E0* pPanel)
{
    bool bCentered = pPanel->pOwner->pInfo->nType == 40 && pPanel->pState && pPanel->pState->b371 && pPanel->pState->b376;
    pPanel->tRect.nLeft = pPanel->n38 - pPanel->n48;
    pPanel->tRect.nTop = 0;
    pPanel->tRect.nRight = pPanel->tRect.nLeft + pPanel->n4C;
    pPanel->tRect.nBottom = 0;
    int nOffset = bCentered ? pPanel->n4C / 2 : 0;
    pPanel->tInner.nTop = pPanel->n108 + pPanel->n44;
    pPanel->tInner.nBottom = pPanel->tInner.nTop - pPanel->n10C;
    pPanel->tInner.nLeft = nOffset;
    pPanel->tInner.nRight = nOffset;
}
