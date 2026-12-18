// Returns, by value, an object 0x140AD1780 builds from the value at +0x168.

struct sub_0000000140ACF840_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140ACF840_Result(int nValue);   // 0x0000000140AD1780
};

struct sub_0000000140ACF840_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140ACF840_Result Get();
};

// 0x0000000140ACF840
sub_0000000140ACF840_Result sub_0000000140ACF840_Owner::Get()
{
    return sub_0000000140ACF840_Result(nValue);
}
