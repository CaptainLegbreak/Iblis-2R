// Runs 0x140C3CEB0 on the member at +0x178 and returns true.

struct sub_0000000140B05170_Object
{
    char _unk0x00[0x178];
    char tMember;                                    // +0x178
};

void sub_0000000140C3CEB0(void* pMember);   // 0x0000000140C3CEB0

// 0x0000000140B05170
bool sub_0000000140B05170(sub_0000000140B05170_Object* pObject)
{
    sub_0000000140C3CEB0(&pObject->tMember);
    return true;
}
