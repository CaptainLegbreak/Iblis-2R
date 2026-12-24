struct Context_14083C620;
union Key_1405193F0
{
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
    unsigned long long nRaw;
};

struct Binding_1405193F0
{
    unsigned int nHigh;     // 0x00
    void (*pfnHandler)(Context_14083C620*);   // 0x08
};


extern void* g_0000000141D3A190;   // 0x0000000141D3A190
int sub_000000014054B2E0();   // 0x000000014054B2E0
void sub_000000014083C620(Context_14083C620* pOwner);   // 0x000000014083C620
void sub_00000001406788B0(void** pRegistry, const Key_1405193F0* pKey, const Binding_1405193F0* pBinding);   // 0x00000001406788B0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_14083C670
{
    Binding_1405193F0 tBinding;     // 0x00
    Key_1405193F0 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x000000014083C670
void sub_000000014083C670()
{
    Args_14083C670 tArgs;
    tArgs.tKey.nLow = sub_000000014054B2E0();
    tArgs.tKey.nHigh = sub_000000014054B2E0();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_000000014083C620;
    sub_00000001406788B0(&g_0000000141D3A190, &tArgs.tKey, &tArgs.tBinding);
}
