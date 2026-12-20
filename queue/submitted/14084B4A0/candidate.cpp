struct Interface_141D0B640;

struct Interface_141D0B640_VTable
{
    void* unk0x000[0x308 / 8];
    void (*Slot308)(Interface_141D0B640* pThis, void* pResource);   // 0x308
};

struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
};

extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640

struct Holder_14084B4A0
{
    unsigned char pad000[0x40];
    void* pResource040;          // 0x040
    unsigned char pad048[0x40];
    void* pResource088;          // 0x088
    unsigned char pad090[0x40];
    void* pResource0D0;          // 0x0D0
    unsigned char pad0D8[0x40];
    void* pResource118;          // 0x118
    unsigned char pad120[0x40];
    void* pResource160;          // 0x160
};

inline void Release_14084B4A0(Interface_141D0B640* pInterface, void*& pResource)
{
    if (pResource)
    {
        pInterface->vtbl->Slot308(pInterface, pResource);
        pResource = nullptr;
    }
}

// Hands the holder's five resources back to the interface (slot 0x308) and clears them.
// 0x000000014084B4A0
void sub_000000014084B4A0(void* pUnused, Holder_14084B4A0* pHolder)
{
    Interface_141D0B640* pInterface = g_0000000141D0B640;
    Release_14084B4A0(pInterface, pHolder->pResource040);
    Release_14084B4A0(pInterface, pHolder->pResource0D0);
    Release_14084B4A0(pInterface, pHolder->pResource088);
    Release_14084B4A0(pInterface, pHolder->pResource118);
    Release_14084B4A0(pInterface, pHolder->pResource160);
}
