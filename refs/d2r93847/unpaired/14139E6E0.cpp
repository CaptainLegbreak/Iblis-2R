// D2BackendServiceSystem.cpp: returns, by value, what 0x14139E720 gives for the entry at +0x50D000.

struct sub_000000014139E720_Result
{
    void* pValue;                                    // +0x00

    sub_000000014139E720_Result();
};

struct sub_000000014139E6E0_System
{
    char _unk0x000000[0x50D000];
    char tEntry50D000;                                   // +0x50D000

    sub_000000014139E720_Result Get(void* pEntry);   // 0x000000014139E720
    sub_000000014139E720_Result GetEntry50D000();
};

// 0x000000014139E6E0
sub_000000014139E720_Result sub_000000014139E6E0_System::GetEntry50D000()
{
    return Get(&tEntry50D000);
}
