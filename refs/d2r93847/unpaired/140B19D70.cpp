// Runs 0x140A72540 on the member at +0x90 and returns true.

struct sub_0000000140B19D70_Object
{
    char _unk0x00[0x90];
    char tMember;                                    // +0x90
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B19D70
bool sub_0000000140B19D70(sub_0000000140B19D70_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
