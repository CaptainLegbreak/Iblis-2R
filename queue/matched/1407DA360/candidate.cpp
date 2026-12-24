struct Interface_141C1C470;

struct Interface_141C1C470_VTable
{
    void* unk0x000[0x308 / 8];
    void (*Slot308)(Interface_141C1C470* pThis, void* pResource);   // 0x308
};

struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
};

extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470

struct Holder_1407DA360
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

inline void Release_1407DA360(Interface_141C1C470* pInterface, void*& pResource)
{
    if (pResource)
    {
        pInterface->vtbl->Slot308(pInterface, pResource);
        pResource = nullptr;
    }
}

// Hands the holder's five resources back to the interface (slot 0x308) and clears them.
// 0x00000001407DA360
void sub_00000001407DA360(void* pUnused, Holder_1407DA360* pHolder)
{
    Interface_141C1C470* pInterface = g_0000000141C1C470;
    Release_1407DA360(pInterface, pHolder->pResource040);
    Release_1407DA360(pInterface, pHolder->pResource0D0);
    Release_1407DA360(pInterface, pHolder->pResource088);
    Release_1407DA360(pInterface, pHolder->pResource118);
    Release_1407DA360(pInterface, pHolder->pResource160);
}
