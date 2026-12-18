// Returns, by value, an object 0x141B44280 constructs from the argument.

struct sub_0000000141B1EAC0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1EAC0_Result(int Value);   // 0x0000000141B44280
};

struct sub_0000000141B1EAC0_Owner
{
    sub_0000000141B1EAC0_Result Make(int Value);
};

// 0x0000000141B1EAC0
sub_0000000141B1EAC0_Result sub_0000000141B1EAC0_Owner::Make(int Value)
{
    return sub_0000000141B1EAC0_Result(Value);
}
