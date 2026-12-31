struct Node_140C230E0
{
    char pad00[0x18];
    struct Holder_1404B4F60* pHolder;             // 0x18
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x30 - 0x24];
    Node_140C230E0* pNext;                  // 0x30
    Node_140C230E0* pPrev;                  // 0x38
};

extern Node_140C230E0* g_0000000141DBBA00;   // 0x0000000141DBBA00
struct Asset_1404B4F60
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20
    char pad24[0x8C];
    void** ppUser;                          // 0xB0
};
struct Holder_1404B4F60
{
    char pad00[0x20];
    Asset_1404B4F60* pAsset;                       // 0x20
};
struct Device
{
    void** pVtbl;                           // 0x00
};
struct DeviceHolder { char prefix[0x20]; Device device; };
struct Renderer { void* prefix; DeviceHolder* holder; };
Renderer* sub_00000001404B1D20();   // 0x00000001404B1D20
extern void* g_0000000141D26E98;   // 0x0000000141D26E98
extern void* g_0000000141D26BC8;   // 0x0000000141D26BC8
extern int g_0000000141DEF188;   // 0x0000000141DEF188
extern int g_0000000141D6B9E8;   // 0x0000000141D6B9E8
extern unsigned int g_0000000141D6B9E4;   // 0x0000000141D6B9E4
extern unsigned int g_0000000141D6B9E0;   // 0x0000000141D6B9E0
extern "C" __declspec(dllimport) unsigned long long GetTickCount64();
void sub_00000001404B50A0();   // 0x00000001404B50A0
void sub_0000000140C22FA0(void* p0, Node_140C230E0* pNode);   // 0x0000000140C22FA0
void* sub_0000000140C22E20(void* p0, int n1, int n2);   // 0x0000000140C22E20
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_000000014066B5C0(void* pRegistry);   // 0x000000014066B5C0
inline bool IsLoaded(const Node_140C230E0* p)
{
    if (p->nFlags & 2)
        return false;
    if (!p->pHolder)
        return false;
    const Asset_1404B4F60* pAsset = p->pHolder->pAsset;
    if (!pAsset)
        return false;
    return (pAsset->ppUser && *pAsset->ppUser) || (pAsset->nFlags & 1);
}
inline bool IsFull(unsigned int nUsed) { return static_cast<float>(nUsed) > static_cast<float>(g_0000000141D6B9E0) * 0.75f; }

// Ends the frame: drops what the cache does not use any more and keeps it under three quarters of its limit.
// 0x00000001404B4F60
void sub_00000001404B4F60()
{
    Renderer* pRenderer = sub_00000001404B1D20();
    g_0000000141D26BC8 = nullptr;
    Device* pDevice = &pRenderer->holder->device;
    reinterpret_cast<void (*)(Device*, void*, unsigned char, unsigned char, int)>(pDevice->pVtbl[0x2A])(pDevice, g_0000000141D26E98, 9, 1, -1);
    pDevice = &pRenderer->holder->device;
    reinterpret_cast<void (*)(Device*)>(pDevice->pVtbl[0x44])(pDevice);
    sub_00000001404B50A0();
    ++g_0000000141DEF188;
    int n = 0;
    for (Node_140C230E0* p = g_0000000141DBBA00; p;)
    {
        Node_140C230E0* pNext = p->pNext;
        if (IsLoaded(p))
            sub_0000000140C22FA0(nullptr, p);
        ++n;
        p = pNext;
        if (n > g_0000000141D6B9E8)
            break;
    }
    const unsigned int nUsed = g_0000000141D6B9E4;
    GetTickCount64();
    if (IsFull(nUsed))
    {
        do
        {
            if (!sub_0000000140C22E20(nullptr, 0, 0))
                break;
        } while (IsFull(g_0000000141D6B9E4));
    }
    sub_000000014066B5C0(sub_000000014066B4D0());
}
