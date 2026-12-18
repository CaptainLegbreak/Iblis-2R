// Runs 0x140A72540 on the member at +0x70 and reports success.

struct sub_0000000140B19D30_Object
{
    char _unk0x00[0x70];
    char tMember;                                    // +0x70
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B19D30
bool sub_0000000140B19D30(sub_0000000140B19D30_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
