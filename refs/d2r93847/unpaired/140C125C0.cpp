// Runs 0x140C0DB20 on the member at +0x50 and reports success.

struct sub_0000000140C125C0_Object
{
    char _unk0x00[0x50];
    char tMember;                                    // +0x50
};

void sub_0000000140C0DB20(void* pMember);   // 0x0000000140C0DB20

// 0x0000000140C125C0
bool sub_0000000140C125C0(sub_0000000140C125C0_Object* pObject)
{
    sub_0000000140C0DB20(&pObject->tMember);
    return true;
}
