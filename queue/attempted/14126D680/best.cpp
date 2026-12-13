extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58

void sub_0000000140713320();   // 0x0000000140713320

struct Message_14126D680
{
    char unk0x00[0x10];
    int nCachedSize;                        // 0x10
    int nUnk14;                             // 0x14
    int nUnk18;                             // 0x18
    int nUnk1C;                             // 0x1C
    void* pUnk20;                           // 0x20
    void* pUnk28;                           // 0x28
    char unk0x30[0x48 - 0x30];
    int nUnk48;                             // 0x48
    bool bUnk4C;                            // 0x4C
    void* pUnk50;                           // 0x50
    char unk0x58[0x70 - 0x58];
    void* pString70;                        // 0x70
    char unk0x78[0xA8 - 0x78];
    void* pUnkA8;                           // 0xA8
    void* pStringB0;                        // 0xB0
    void* pStringB8;                        // 0xB8
    void* pStringC0;                        // 0xC0
    int nUnkC8;                             // 0xC8
};

// Shared constructor: registers defaults, points the string fields at the empty string and clears the rest.
// 0x000000014126D680
void sub_000000014126D680(Message_14126D680* pThis)
{
    sub_0000000140713320();
    pThis->pString70 = g_0000000141DEAF58;
    pThis->pStringB0 = g_0000000141DEAF58;
    pThis->pStringB8 = g_0000000141DEAF58;
    pThis->pStringC0 = g_0000000141DEAF58;
    pThis->nUnk14 = 0;
    pThis->nUnk18 = 0;
    pThis->nUnk1C = 0;
    pThis->pUnk28 = nullptr;
    pThis->pUnk20 = nullptr;
    pThis->nUnk48 = 0;
    pThis->pUnk50 = nullptr;
    pThis->bUnk4C = false;
    pThis->pUnkA8 = nullptr;
    pThis->nUnkC8 = 0;
    pThis->nCachedSize = 0;
}
