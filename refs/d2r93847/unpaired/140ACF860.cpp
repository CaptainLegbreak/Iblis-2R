// Returns, by value, an object 0x140AD1B10 builds from the value at +0x168.

struct sub_0000000140ACF860_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140ACF860_Result(int nValue);   // 0x0000000140AD1B10
};

struct sub_0000000140ACF860_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140ACF860_Result Get();
};

// 0x0000000140ACF860
sub_0000000140ACF860_Result sub_0000000140ACF860_Owner::Get()
{
    return sub_0000000140ACF860_Result(nValue);
}
