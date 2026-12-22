struct Context_1408ADAC0;
union Key_140587E00
{
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
    unsigned long long nRaw;
};

struct Binding_140587E00
{
    unsigned int nHigh;     // 0x00
    void (*pfnHandler)(Context_1408ADAC0*);   // 0x08
};


extern void* g_0000000141E29410;   // 0x0000000141E29410
int sub_00000001405BA470();   // 0x00000001405BA470
void sub_00000001408ADAC0(Context_1408ADAC0* pOwner);   // 0x00000001408ADAC0
void sub_00000001406E84E0(void** pRegistry, const Key_140587E00* pKey, const Binding_140587E00* pBinding);   // 0x00000001406E84E0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_1408ADB10
{
    Binding_140587E00 tBinding;     // 0x00
    Key_140587E00 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x00000001408ADB10
void sub_00000001408ADB10()
{
    Args_1408ADB10 tArgs;
    tArgs.tKey.nLow = sub_00000001405BA470();
    tArgs.tKey.nHigh = sub_00000001405BA470();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_00000001408ADAC0;
    sub_00000001406E84E0(&g_0000000141E29410, &tArgs.tKey, &tArgs.tBinding);
}
