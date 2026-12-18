// Returns, by value, an object 0x141B442F0 constructs from the argument.

struct sub_0000000141B1EC50_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1EC50_Result(int Value);   // 0x0000000141B442F0
};

struct sub_0000000141B1EC50_Owner
{
    sub_0000000141B1EC50_Result Make(int Value);
};

// 0x0000000141B1EC50
sub_0000000141B1EC50_Result sub_0000000141B1EC50_Owner::Make(int Value)
{
    return sub_0000000141B1EC50_Result(Value);
}
