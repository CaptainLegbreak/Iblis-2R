// From a member at +0xA8 back to its owner: returns the pointer at +0x1E8 of what sub_00000001413C9F80 returns for the owner.

struct sub_00000001413C8080_Result
{
    char unk0x000[0x1E8];
    void* pValue;                   // +0x1E8
};

sub_00000001413C8080_Result* sub_00000001413C9F80(void* pOwner);   // 0x00000001413C9F80

// 0x00000001413C8080
void* sub_00000001413C8080(char* pMember)
{
    return sub_00000001413C9F80(pMember - 0xA8)->pValue;
}
