// Returns, by value, an object 0x140B2C280 builds from the value at +0x168.

struct sub_0000000140B2BBC0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140B2BBC0_Result(int nValue);   // 0x0000000140B2C280
};

struct sub_0000000140B2BBC0_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140B2BBC0_Result Get();
};

// 0x0000000140B2BBC0
sub_0000000140B2BBC0_Result sub_0000000140B2BBC0_Owner::Get()
{
    return sub_0000000140B2BBC0_Result(nValue);
}
