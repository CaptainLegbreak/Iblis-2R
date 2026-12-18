// Returns, by value, an object 0x140AB5980 builds from the int at +0x168.

struct sub_0000000140AB3970_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140AB3970_Result(int nValue);   // 0x0000000140AB5980
};

struct sub_0000000140AB3970_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140AB3970_Result Get();
};

// 0x0000000140AB3970
sub_0000000140AB3970_Result sub_0000000140AB3970_Owner::Get()
{
    return sub_0000000140AB3970_Result(nValue);
}
