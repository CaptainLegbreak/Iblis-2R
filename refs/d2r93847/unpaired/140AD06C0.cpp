// Returns, by value, an object 0x140AD2C90 builds from the value at +0x168.

struct sub_0000000140AD06C0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140AD06C0_Result(int nValue);   // 0x0000000140AD2C90
};

struct sub_0000000140AD06C0_Owner
{
    char _unk0x000[0x168];
    int nValue;                                      // +0x168

    sub_0000000140AD06C0_Result Get();
};

// 0x0000000140AD06C0
sub_0000000140AD06C0_Result sub_0000000140AD06C0_Owner::Get()
{
    return sub_0000000140AD06C0_Result(nValue);
}
