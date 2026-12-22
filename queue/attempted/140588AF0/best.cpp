struct Owner_140588AA0;
union Key_140588AF0
{
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
    unsigned long long nRaw;
};

struct Binding_140588AF0
{
    unsigned int nHigh;     // 0x00
    void (*pfnHandler)(Owner_140588AA0*);   // 0x08
};


extern void* g_0000000141E29410;   // 0x0000000141E29410
int sub_000000014059B890();   // 0x000000014059B890
void sub_0000000140588AA0(Owner_140588AA0* pOwner);   // 0x0000000140588AA0
void sub_00000001406E84E0(void** pRegistry, const Key_140588AF0* pKey, const Binding_140588AF0* pBinding);   // 0x00000001406E84E0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_140588AF0
{
    Binding_140588AF0 tBinding;     // 0x00
    Key_140588AF0 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x0000000140588AF0
void sub_0000000140588AF0()
{
    Args_140588AF0 tArgs;
    tArgs.tKey.nLow = sub_000000014059B890();
    tArgs.tKey.nHigh = sub_000000014059B890();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_0000000140588AA0;
    sub_00000001406E84E0(&g_0000000141E29410, &tArgs.tKey, &tArgs.tBinding);
}
