// Returns, by value, what 0x141780BB0 gives for the object 0x14139FA10 returns.

struct sub_000000014139FAC0_Result
{
    void* pValue;                                    // +0x00

    sub_000000014139FAC0_Result();
};

struct sub_000000014139FAC0_Object
{
    sub_000000014139FAC0_Result Get();   // 0x0000000141780BB0
};

sub_000000014139FAC0_Object* sub_000000014139FA10();   // 0x000000014139FA10

// 0x000000014139FAC0
sub_000000014139FAC0_Result sub_000000014139FAC0()
{
    sub_000000014139FAC0_Object* pObject = sub_000000014139FA10();
    return pObject->Get();
}
