// Returns, by value, an object 0x141B43FD0 constructs from the argument.

struct sub_0000000141B1DC40_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1DC40_Result(float Value);   // 0x0000000141B43FD0
};

struct sub_0000000141B1DC40_Owner
{
    sub_0000000141B1DC40_Result Make(float Value);
};

// 0x0000000141B1DC40
sub_0000000141B1DC40_Result sub_0000000141B1DC40_Owner::Make(float Value)
{
    return sub_0000000141B1DC40_Result(Value);
}
