// Returns, by value, an object 0x140AD0E90 builds from the int at +0x168.

struct sub_0000000140ACF610_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140ACF610_Result(int nValue);   // 0x0000000140AD0E90
};

struct sub_0000000140ACF610_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140ACF610_Result Get();
};

// 0x0000000140ACF610
sub_0000000140ACF610_Result sub_0000000140ACF610_Owner::Get()
{
    return sub_0000000140ACF610_Result(nValue);
}
