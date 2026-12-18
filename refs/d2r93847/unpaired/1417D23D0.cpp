// Runs 0x1417D2090 on the object, then 0x1417D2230 on its member at +0x20 (tail call).

struct sub_00000001417D23D0_Object
{
    char _unk0x00[0x20];
    char tMember;                                    // +0x20
};

void sub_00000001417D2090(sub_00000001417D23D0_Object* pObject);   // 0x00000001417D2090
void sub_00000001417D2230(void* pMember);   // 0x00000001417D2230

// 0x00000001417D23D0
void sub_00000001417D23D0(sub_00000001417D23D0_Object* pObject)
{
    sub_00000001417D2090(pObject);
    sub_00000001417D2230(&pObject->tMember);
}
