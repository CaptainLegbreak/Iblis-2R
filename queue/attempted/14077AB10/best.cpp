// Takes the settings' manager when one is supplied; otherwise creates the default manager, publishes it and
// initialises it. Returns false when it cannot be created or initialised.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
inline void* Allocate_14077AB10(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}
struct sub_000000014077ABD0_Obj
{
    virtual void Destroy(int nFlags);
};
extern bool g_0000000141E0ABBD;   // 0x0000000141E0ABBD
extern sub_000000014077ABD0_Obj* g_0000000141CFAEB0;   // 0x0000000141CFAEB0
extern const char g_00000001416692D0[];   // 0x00000001416692D0
bool sub_0000000140781950();   // 0x0000000140781950
struct Pair_14077AB10
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};
#pragma pack(push, 4)
struct Manager_14077AB10
{
    const void* pVtbl;                      // 0x00
    Pair_14077AB10 tPair;                   // 0x08
    unsigned long long n18;                 // 0x18
    int n20;                                // 0x20
    unsigned long long n24;                 // 0x24 (unaligned)
    char aUnk2C[0x14];
    int n40;                                // 0x40
    char aUnk44[0x64];
    int nA8;                                // 0xA8
    char aUnkAC[0x8C];
    unsigned long long n138;                // 0x138
    unsigned long long n140;                // 0x140
    int n148;                               // 0x148
    int n14C;                               // 0x14C
};
#pragma pack(pop)
struct Settings_14077AB10
{
    char aUnk00[0x88];
    sub_000000014077ABD0_Obj* pManager;     // 0x88
};
// 0x000000014077AB10
bool sub_000000014077AB10(void* pThis, const Settings_14077AB10* pSettings)
{
    (void)pThis;
    if (pSettings->pManager)
    {
        g_0000000141CFAEB0 = pSettings->pManager;
        return true;
    }
    Manager_14077AB10* pManager = static_cast<Manager_14077AB10*>(Allocate_14077AB10(sizeof(Manager_14077AB10)));
    g_0000000141E0ABBD = true;
    if (!pManager)
    {
        g_0000000141CFAEB0 = nullptr;
        return false;
    }
    g_0000000141CFAEB0 = reinterpret_cast<sub_000000014077ABD0_Obj*>(pManager);
    pManager->pVtbl = g_00000001416692D0;
    pManager->tPair = {};
    pManager->n24 = 0xFFFF;
    pManager->n18 = 0;
    pManager->n20 = 0;
    pManager->n40 = 0;
    pManager->nA8 = 0;
    pManager->n138 = 0;
    pManager->n140 = 0;
    pManager->n148 = 0;
    pManager->n14C = 0;
    if (sub_0000000140781950())
        return true;
    return false;
}
