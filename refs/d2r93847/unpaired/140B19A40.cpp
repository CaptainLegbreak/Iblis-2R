// Runs 0x140A72540 on the member at +0xA0 and returns true.

struct sub_0000000140B19A40_Object
{
    char _unk0x00[0xA0];
    char tMember;                                    // +0xA0
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B19A40
bool sub_0000000140B19A40(sub_0000000140B19A40_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
