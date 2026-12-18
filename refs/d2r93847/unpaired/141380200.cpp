// Returns, by value, the backend entry at +0x50D020 of the service system (0x14139E700 on the block 0x14139DC70 returns).

struct sub_000000014139DC70_Record;

struct sub_000000014139E720_Result
{
    void* pValue;                                    // +0x00

    sub_000000014139E720_Result();
};

struct sub_000000014139E700_System
{
    sub_000000014139E720_Result GetEntry50D020();   // 0x000000014139E700
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70

// 0x0000000141380200
sub_000000014139E720_Result sub_0000000141380200()
{
    sub_000000014139E700_System* pSystem = (sub_000000014139E700_System*)sub_000000014139DC70();
    return pSystem->GetEntry50D020();
}
