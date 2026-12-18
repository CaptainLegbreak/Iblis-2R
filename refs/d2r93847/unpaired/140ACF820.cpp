// Returns, by value, an object 0x140AD1350 builds from the value at +0x168.

struct sub_0000000140ACF820_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140ACF820_Result(int nValue);   // 0x0000000140AD1350
};

struct sub_0000000140ACF820_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140ACF820_Result Get();
};

// 0x0000000140ACF820
sub_0000000140ACF820_Result sub_0000000140ACF820_Owner::Get()
{
    return sub_0000000140ACF820_Result(nValue);
}
