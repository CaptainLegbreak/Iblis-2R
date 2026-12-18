// Returns, by value, what the second virtual function of the object embedded at +0x20 of the owner's
// record (+8) returns.

struct sub_0000000140F11450_Result
{
    void* pValue;                                    // +0x00

    sub_0000000140F11450_Result();
};

struct sub_0000000140F11450_Inner
{
    virtual void Virtual0();
    virtual sub_0000000140F11450_Result Virtual1();
};

struct sub_0000000140F11450_Record
{
    char _unk0x00[0x20];
    sub_0000000140F11450_Inner tInner;                      // +0x20
};

struct sub_0000000140F11450_Owner
{
    char _unk0x00[8];
    sub_0000000140F11450_Record* pRecord;                   // +8

    sub_0000000140F11450_Result Get();
};

// 0x0000000140F11450
sub_0000000140F11450_Result sub_0000000140F11450_Owner::Get()
{
    return pRecord->tInner.Virtual1();
}
