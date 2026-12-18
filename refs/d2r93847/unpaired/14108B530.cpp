// Returns, by value, what the second virtual function of the object embedded at +0x20 of the owner's
// record (+0x10) returns.

struct sub_000000014108B530_Result
{
    void* pValue;                                    // +0x00

    sub_000000014108B530_Result();
};

struct sub_000000014108B530_Inner
{
    virtual void Virtual0();
    virtual sub_000000014108B530_Result Virtual1();
};

struct sub_000000014108B530_Record
{
    char _unk0x00[0x20];
    sub_000000014108B530_Inner tInner;                      // +0x20
};

struct sub_000000014108B530_Owner
{
    char _unk0x00[0x10];
    sub_000000014108B530_Record* pRecord;                   // +0x10

    sub_000000014108B530_Result Get();
};

// 0x000000014108B530
sub_000000014108B530_Result sub_000000014108B530_Owner::Get()
{
    return pRecord->tInner.Virtual1();
}
