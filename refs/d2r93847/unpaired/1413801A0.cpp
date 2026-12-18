// Returns, by value, the backend entry at +0x50D040 of the service system (0x14139E6C0 on the block 0x14139DC70 returns).

struct sub_000000014139DC70_Record;

struct sub_000000014139E720_Result
{
    void* pValue;                                    // +0x00

    sub_000000014139E720_Result();
};

struct sub_000000014139E6C0_System
{
    sub_000000014139E720_Result GetEntry50D040();   // 0x000000014139E6C0
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x00000001413801A0
sub_000000014139E720_Result sub_00000001413801A0()
{
    sub_000000014139E6C0_System* pSystem = (sub_000000014139E6C0_System*)sub_000000014139DC70();
    return pSystem->GetEntry50D040();
}
