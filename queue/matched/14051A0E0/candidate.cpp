struct Owner_14051A090;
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
    void (*pfnHandler)(Owner_14051A090*);   // 0x08
};


extern void* g_0000000141D3A190;   // 0x0000000141D3A190
int sub_000000014052CF60();   // 0x000000014052CF60
void sub_000000014051A090(Owner_14051A090* pOwner);   // 0x000000014051A090
void sub_00000001406788B0(void** pRegistry, const Key_1405193F0* pKey, const Binding_1405193F0* pBinding);   // 0x00000001406788B0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_14051A0E0
{
    Binding_1405193F0 tBinding;     // 0x00
    Key_1405193F0 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x000000014051A0E0
void sub_000000014051A0E0()
{
    Args_14051A0E0 tArgs;
    tArgs.tKey.nLow = sub_000000014052CF60();
    tArgs.tKey.nHigh = sub_000000014052CF60();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_000000014051A090;
    sub_00000001406788B0(&g_0000000141D3A190, &tArgs.tKey, &tArgs.tBinding);
}
