// Returns, by value, an object 0x140AD0740 builds from the int at +0x168.

struct sub_0000000140ACF5F0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140ACF5F0_Result(int nValue);   // 0x0000000140AD0740
};

struct sub_0000000140ACF5F0_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140ACF5F0_Result Get();
};

// 0x0000000140ACF5F0
sub_0000000140ACF5F0_Result sub_0000000140ACF5F0_Owner::Get()
{
    return sub_0000000140ACF5F0_Result(nValue);
}
