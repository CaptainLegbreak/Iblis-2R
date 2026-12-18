// Runs 0x140A72540 on the member at +0x68 and reports success.

struct sub_0000000140B19D50_Object
{
    char _unk0x00[0x68];
    char tMember;                                    // +0x68
};

void sub_0000000140A72540(void* pMember);   // 0x0000000140A72540

// 0x0000000140B19D50
bool sub_0000000140B19D50(sub_0000000140B19D50_Object* pObject)
{
    sub_0000000140A72540(&pObject->tMember);
    return true;
}
