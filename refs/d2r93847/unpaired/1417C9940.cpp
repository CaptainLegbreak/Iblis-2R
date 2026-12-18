// Runs 0x1417C96B0 on the member at +0x20, then 0x1417C97A0 on the object.

struct sub_00000001417C9940_Object
{
    char _unk0x00[0x20];
    char tMember;                                    // +0x20
};

void sub_00000001417C96B0(void* pMember);   // 0x00000001417C96B0
void sub_00000001417C97A0(sub_00000001417C9940_Object* pObject);   // 0x00000001417C97A0

// 0x00000001417C9940
void sub_00000001417C9940(sub_00000001417C9940_Object* pObject)
{
    sub_00000001417C96B0(&pObject->tMember);
    sub_00000001417C97A0(pObject);
}
