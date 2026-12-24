struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760
{
    void* pFirst;                           // 0x00
    Settings_0000000140CDA760* pSettings;   // 0x08
    char pad10[0x70];
    void* pQueue;                           // 0x80
};
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

void sub_0000000140D25750(void* pQueue, void* pMessage);   // 0x0000000140D25750

// A size as the surfaces keep it.
struct Size_140D50D90
{
    char pad00[4];
    int nWidth;                             // 0x04
    int nHeight;                            // 0x08
};

struct Surface_140D50D90
{
    char pad00[0x50];
    Size_140D50D90* pSize;                  // 0x50
};

struct View_140D50D90
{
    char pad000[0x248];
    int nId;                                // 0x248
    char pad24C[0x56C];
    Surface_140D50D90* pSecondary;          // 0x7B8
    char pad7C0[0x20];
    Surface_140D50D90* pDepth;              // 0x7E0
    Surface_140D50D90* pMain;               // 0x7E8
};

// The 0x24-byte "view sizes" message.
struct ViewSizes_140D50D90
{
    int nSize;                              // 0x00
    int nUnused04;                          // 0x04
    short nType;                            // 0x08
    unsigned char nFlags;                   // 0x0A
    unsigned char nUnused0B;                // 0x0B
    int nSecondaryHeight;                   // 0x0C
    int nSecondaryWidth;                    // 0x10
    int nMainHeight;                        // 0x14
    int nMainWidth;                         // 0x18
    int nDepthHeight;                       // 0x1C
    int nId;                                // 0x20

    ViewSizes_140D50D90() {}
};

// Posts the sizes of a view's main, secondary and depth surfaces (zero for a missing one) to the render queue.
// 0x0000000140D50D90
void sub_0000000140D50D90(void* pUnused, View_140D50D90* pView)
{
    int nMainHeight = 0;
    int nMainWidth = 0;
    int nSecondaryHeight = 0;
    int nSecondaryWidth = 0;
    int nDepthHeight = 0;
    Size_140D50D90* pSize = pView->pMain->pSize;
    if (pSize)
    {
        nMainHeight = pSize->nHeight;
        nMainWidth = pSize->nWidth;
    }
    if (pView->pSecondary && pView->pSecondary->pSize)
    {
        nSecondaryHeight = pView->pSecondary->pSize->nHeight;
        nSecondaryWidth = pView->pSecondary->pSize->nWidth;
    }
    if (pView->pDepth && pView->pDepth->pSize)
        nDepthHeight = pView->pDepth->pSize->nHeight;
    ViewSizes_140D50D90 tMessage;
    tMessage.nId = pView->nId;
    tMessage.nMainHeight = nMainHeight;
    tMessage.nSize = 0x24;
    tMessage.nType = 4;
    tMessage.nFlags = 0;
    tMessage.nMainWidth = nMainWidth;
    tMessage.nSecondaryHeight = nSecondaryHeight;
    tMessage.nSecondaryWidth = nSecondaryWidth;
    tMessage.nDepthHeight = nDepthHeight;
    sub_0000000140D25750(g_00000001418A95B8->pQueue, &tMessage);
}
