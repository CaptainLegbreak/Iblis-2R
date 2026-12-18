// Returns, by value, an object 0x141B44100 constructs from the argument.

struct sub_0000000141B1EAA0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1EAA0_Result(float Value);   // 0x0000000141B44100
};

struct sub_0000000141B1EAA0_Owner
{
    sub_0000000141B1EAA0_Result Make(float Value);
};

// 0x0000000141B1EAA0
sub_0000000141B1EAA0_Result sub_0000000141B1EAA0_Owner::Make(float Value)
{
    return sub_0000000141B1EAA0_Result(Value);
}
