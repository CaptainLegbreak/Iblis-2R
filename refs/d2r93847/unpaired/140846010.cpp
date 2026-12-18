// Returns the address of the global 0x14246E8C0.

struct D2UIMessagePoolStrc
{
    char _unk0x00[0x08];
};

extern D2UIMessagePoolStrc g_000000014246E8C0;   // 0x000000014246E8C0

// 0x0000000140846010
D2UIMessagePoolStrc* sub_0000000140846010()
{
    return &g_000000014246E8C0;
}
