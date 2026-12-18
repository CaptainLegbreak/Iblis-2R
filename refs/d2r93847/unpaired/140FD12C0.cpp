// Runs 0x140FCFED0 on the member at +0xB8 and returns the object.

struct sub_0000000140FD12C0_Object
{
    char _unk0x00[0xB8];
    char tMember;                                    // +0xB8
};

void sub_0000000140FCFED0(void* pMember);   // 0x0000000140FCFED0

// 0x0000000140FD12C0
sub_0000000140FD12C0_Object* sub_0000000140FD12C0(sub_0000000140FD12C0_Object* pObject)
{
    sub_0000000140FCFED0(&pObject->tMember);
    return pObject;
}
