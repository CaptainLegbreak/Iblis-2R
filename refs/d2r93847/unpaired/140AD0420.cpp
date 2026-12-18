// Returns, by value, an object 0x140AD2280 builds from the value at +0x168.

struct sub_0000000140AD0420_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140AD0420_Result(int nValue);   // 0x0000000140AD2280
};

struct sub_0000000140AD0420_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140AD0420_Result Get();
};

// 0x0000000140AD0420
sub_0000000140AD0420_Result sub_0000000140AD0420_Owner::Get()
{
    return sub_0000000140AD0420_Result(nValue);
}
