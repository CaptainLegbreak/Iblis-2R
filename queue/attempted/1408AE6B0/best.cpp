struct Context_1408AE660;
union Key_1408AE6B0
{
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
    unsigned long long nRaw;
};

struct Binding_1408AE6B0
{
    unsigned int nHigh;     // 0x00
    void (*pfnHandler)(Context_1408AE660*);   // 0x08
};


extern void* g_0000000141E29410;   // 0x0000000141E29410
int sub_000000014053D680();   // 0x000000014053D680
void sub_00000001408AE660(Context_1408AE660* pOwner);   // 0x00000001408AE660
void sub_00000001406E84E0(void** pRegistry, const Key_1408AE6B0* pKey, const Binding_1408AE6B0* pBinding);   // 0x00000001406E84E0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_1408AE6B0
{
    Binding_1408AE6B0 tBinding;     // 0x00
    Key_1408AE6B0 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x00000001408AE6B0
void sub_00000001408AE6B0()
{
    Args_1408AE6B0 tArgs;
    tArgs.tKey.nLow = sub_000000014053D680();
    tArgs.tKey.nHigh = sub_000000014053D680();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_00000001408AE660;
    sub_00000001406E84E0(&g_0000000141E29410, &tArgs.tKey, &tArgs.tBinding);
}
