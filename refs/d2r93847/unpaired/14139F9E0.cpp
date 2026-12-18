// Returns, by value, what 0x141780B40 gives for the object 0x14139FA10 returns.

struct sub_000000014139F9E0_Result
{
    void* pValue;                                    // +0x00

    sub_000000014139F9E0_Result();
};

struct sub_000000014139F9E0_Object
{
    sub_000000014139F9E0_Result Get();   // 0x0000000141780B40
};

sub_000000014139F9E0_Object* sub_000000014139FA10();   // 0x000000014139FA10

// 0x000000014139F9E0
sub_000000014139F9E0_Result sub_000000014139F9E0()
{
    sub_000000014139F9E0_Object* pObject = sub_000000014139FA10();
    return pObject->Get();
}
