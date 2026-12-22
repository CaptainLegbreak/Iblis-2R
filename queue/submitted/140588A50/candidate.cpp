struct Owner_1405888E0;
union Key_140588A50
{
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
    unsigned long long nRaw;
};

struct Binding_140588A50
{
    unsigned int nHigh;     // 0x00
    void (*pfnHandler)(Owner_1405888E0*);   // 0x08
};


extern void* g_0000000141E29410;   // 0x0000000141E29410
int sub_0000000140599F10();   // 0x0000000140599F10
void sub_00000001405888E0(Owner_1405888E0* pOwner);   // 0x00000001405888E0
void sub_00000001406E84E0(void** pRegistry, const Key_140588A50* pKey, const Binding_140588A50* pBinding);   // 0x00000001406E84E0

// The key and the binding, laid out as one block of locals (the original frame holds 0x30 bytes here).
struct Args_140588A50
{
    Binding_140588A50 tBinding;     // 0x00
    Key_140588A50 tKey;             // 0x10
    void* pPad18;
    void* pPad20;
    void* pPad28;
};
// 0x0000000140588A50
void sub_0000000140588A50()
{
    Args_140588A50 tArgs;
    tArgs.tKey.nLow = sub_0000000140599F10();
    tArgs.tKey.nHigh = sub_0000000140599F10();
    tArgs.tBinding.nHigh = (unsigned int)(tArgs.tKey.nRaw >> 32);
    tArgs.tBinding.pfnHandler = sub_00000001405888E0;
    sub_00000001406E84E0(&g_0000000141E29410, &tArgs.tKey, &tArgs.tBinding);
}
