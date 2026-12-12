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
    void (*pfnHandler)();   // 0x08
};

struct Registry_140588A50;

extern Registry_140588A50 g_0000000141E29410;   // 0x0000000141E29410
unsigned int sub_0000000140599F10();   // 0x0000000140599F10
void sub_00000001405888E0();   // 0x00000001405888E0
void sub_00000001406E84E0(Registry_140588A50* pRegistry, const Key_140588A50* pKey, const Binding_140588A50* pBinding);   // 0x00000001406E84E0

// 0x0000000140588A50
void sub_0000000140588A50()
{
    Key_140588A50 tKey;
    tKey.nLow = sub_0000000140599F10();
    tKey.nHigh = sub_0000000140599F10();
    Binding_140588A50 tBinding;
    tBinding.nHigh = (unsigned int)(tKey.nRaw >> 32);
    tBinding.pfnHandler = sub_00000001405888E0;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tBinding);
}
