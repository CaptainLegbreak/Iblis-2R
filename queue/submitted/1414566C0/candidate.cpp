// From a member at +0xA8 back to its owner: returns the pointer at +0x1E8 of what sub_00000001414585C0 returns for the owner.

struct sub_00000001414566C0_Result
{
    char unk0x000[0x1E8];
    void* pValue;                   // +0x1E8
};

sub_00000001414566C0_Result* sub_00000001414585C0(void* pOwner);   // 0x00000001414585C0

// 0x00000001414566C0
void* sub_00000001414566C0(char* pMember)
{
    return sub_00000001414585C0(pMember - 0xA8)->pValue;
}
