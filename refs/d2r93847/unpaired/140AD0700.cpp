// Returns, by value, an object 0x140AD3000 builds from the value at +0x168.

struct sub_0000000140AD0700_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140AD0700_Result(int nValue);   // 0x0000000140AD3000
};

struct sub_0000000140AD0700_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140AD0700_Result Get();
};

// 0x0000000140AD0700
sub_0000000140AD0700_Result sub_0000000140AD0700_Owner::Get()
{
    return sub_0000000140AD0700_Result(nValue);
}
