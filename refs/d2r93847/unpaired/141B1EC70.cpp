// Returns, by value, an object 0x141B443C0 constructs from the argument.

struct sub_0000000141B1EC70_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B1EC70_Result(void* pValue);   // 0x0000000141B443C0
};

struct sub_0000000141B1EC70_Owner
{
    sub_0000000141B1EC70_Result Make(void* pValue);
};

// 0x0000000141B1EC70
sub_0000000141B1EC70_Result sub_0000000141B1EC70_Owner::Make(void* pValue)
{
    return sub_0000000141B1EC70_Result(pValue);
}
