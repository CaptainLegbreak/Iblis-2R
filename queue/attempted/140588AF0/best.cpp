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
    void (*pfnHandler)();   // 0x08
};

struct Registry_140588AF0;

extern Registry_140588AF0 g_0000000141E29410;   // 0x0000000141E29410
unsigned int sub_000000014059B890();   // 0x000000014059B890
void sub_0000000140588AA0();   // 0x0000000140588AA0
void sub_00000001406E84E0(Registry_140588AF0* pRegistry, const Key_140588AF0* pKey, const Binding_140588AF0* pBinding);   // 0x00000001406E84E0

// 0x0000000140588AF0
void sub_0000000140588AF0()
{
    Key_140588AF0 tKey;
    tKey.nLow = sub_000000014059B890();
    tKey.nHigh = sub_000000014059B890();
    Binding_140588AF0 tBinding;
    tBinding.nHigh = (unsigned int)(tKey.nRaw >> 32);
    tBinding.pfnHandler = sub_0000000140588AA0;
    sub_00000001406E84E0(&g_0000000141E29410, &tKey, &tBinding);
}
