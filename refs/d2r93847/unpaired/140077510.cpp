// Runs 0x140076FB0 on the member at +0x08 with the second argument, and returns the second argument.

struct sub_0000000140077510_Object
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

void sub_0000000140076FB0(void* pMember, void* pValue);   // 0x0000000140076FB0

// 0x0000000140077510
void* sub_0000000140077510(sub_0000000140077510_Object* pObject, void* pValue)
{
    sub_0000000140076FB0(&pObject->tMember, pValue);
    return pValue;
}
