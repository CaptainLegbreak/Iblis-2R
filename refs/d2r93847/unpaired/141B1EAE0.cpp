// Returns, by value, an object 0x141B44350 constructs from the argument.

struct sub_0000000141B1EAE0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1EAE0_Result(void* pValue);   // 0x0000000141B44350
};

struct sub_0000000141B1EAE0_Owner
{
    sub_0000000141B1EAE0_Result Make(void* pValue);
};

// 0x0000000141B1EAE0
sub_0000000141B1EAE0_Result sub_0000000141B1EAE0_Owner::Make(void* pValue)
{
    return sub_0000000141B1EAE0_Result(pValue);
}
