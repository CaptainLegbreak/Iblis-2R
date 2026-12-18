// Runs 0x140A72540 on the member at +0x80 and reports success.

struct sub_0000000140B1A250_Object
{
    char _unk0x00[0x80];
    char tMember;                                    // +0x80
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B1A250
bool sub_0000000140B1A250(sub_0000000140B1A250_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
