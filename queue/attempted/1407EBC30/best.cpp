// Takes the settings' manager when one is supplied; otherwise creates the default manager, publishes it and
// initialises it. Returns false when it cannot be created or initialised.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
inline void* Allocate_1407EBC30(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}
struct sub_00000001407EBCF0_Obj
{
    virtual void Destroy(int nFlags);
};
extern bool g_0000000141EF9E2D;   // 0x0000000141EF9E2D
extern sub_00000001407EBCF0_Obj* g_0000000141DEA0B8;   // 0x0000000141DEA0B8
extern const char g_00000001417563F8[];   // 0x00000001417563F8
bool sub_00000001407F2A70();   // 0x00000001407F2A70
struct Pair_1407EBC30
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};
#pragma pack(push, 4)
struct Manager_1407EBC30
{
    const void* pVtbl;                      // 0x00
    Pair_1407EBC30 tPair;                   // 0x08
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
struct Settings_1407EBC30
{
    char aUnk00[0x88];
    sub_00000001407EBCF0_Obj* pManager;     // 0x88
};
// 0x00000001407EBC30
bool sub_00000001407EBC30(void* pThis, const Settings_1407EBC30* pSettings)
{
    (void)pThis;
    if (pSettings->pManager)
    {
        g_0000000141DEA0B8 = pSettings->pManager;
        return true;
    }
    Manager_1407EBC30* pManager = static_cast<Manager_1407EBC30*>(Allocate_1407EBC30(sizeof(Manager_1407EBC30)));
    g_0000000141EF9E2D = true;
    if (!pManager)
    {
        g_0000000141DEA0B8 = nullptr;
        return false;
    }
    g_0000000141DEA0B8 = reinterpret_cast<sub_00000001407EBCF0_Obj*>(pManager);
    pManager->pVtbl = g_00000001417563F8;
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
    if (sub_00000001407F2A70())
        return true;
    return false;
}
