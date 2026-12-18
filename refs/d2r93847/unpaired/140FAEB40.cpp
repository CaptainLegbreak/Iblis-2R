// Runs 0x1400DAF30 on the member at +0x20, then 0x140FB1AC0 on the object.

struct sub_0000000140FAEB40_Object
{
    char _unk0x00[0x20];
    char tMember;                                    // +0x20
};

void sub_00000001400DAF30(void* pMember);   // 0x00000001400DAF30
void sub_0000000140FB1AC0(sub_0000000140FAEB40_Object* pObject);   // 0x0000000140FB1AC0

// 0x0000000140FAEB40
void sub_0000000140FAEB40(sub_0000000140FAEB40_Object* pObject)
{
    sub_00000001400DAF30(&pObject->tMember);
    sub_0000000140FB1AC0(pObject);
}
