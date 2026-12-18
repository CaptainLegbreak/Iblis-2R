// Runs 0x1417B9DC0 on the member at +0x3A0 with the second argument, and returns the second argument.

struct sub_00000001417B9F80_Object
{
    char _unk0x00[0x3A0];
    char tMember;                                    // +0x3A0
};

void sub_00000001417B9DC0(void* pMember, void* pValue);   // 0x00000001417B9DC0

// 0x00000001417B9F80
void* sub_00000001417B9F80(sub_00000001417B9F80_Object* pObject, void* pValue)
{
    sub_00000001417B9DC0(&pObject->tMember, pValue);
    return pValue;
}
