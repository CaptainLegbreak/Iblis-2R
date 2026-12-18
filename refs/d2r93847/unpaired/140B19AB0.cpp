// Runs 0x140A72540 on the member at +0x88 and returns true.

struct sub_0000000140B19AB0_Object
{
    char _unk0x00[0x88];
    char tMember;                                    // +0x88
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B19AB0
bool sub_0000000140B19AB0(sub_0000000140B19AB0_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
