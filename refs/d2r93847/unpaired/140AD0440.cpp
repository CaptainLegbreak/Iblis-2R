// Returns, by value, an object 0x140AD26D0 builds from the value at +0x168.

struct sub_0000000140AD0440_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140AD0440_Result(int nValue);   // 0x0000000140AD26D0
};

struct sub_0000000140AD0440_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140AD0440_Result Get();
};

// 0x0000000140AD0440
sub_0000000140AD0440_Result sub_0000000140AD0440_Owner::Get()
{
    return sub_0000000140AD0440_Result(nValue);
}
