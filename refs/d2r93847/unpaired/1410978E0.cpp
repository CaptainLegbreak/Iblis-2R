// Runs 0x14109D300 on the member at +0x2b0, then 0x141099870 on the object.

struct sub_00000001410978E0_Object
{
    char _unk0x00[0x2b0];
    char tMember;                                    // +0x2b0
};

void sub_000000014109D300(void* pMember);   // 0x000000014109D300
void sub_0000000141099870(sub_00000001410978E0_Object* pObject);   // 0x0000000141099870

// 0x00000001410978E0
void sub_00000001410978E0(sub_00000001410978E0_Object* pObject)
{
    sub_000000014109D300(&pObject->tMember);
    sub_0000000141099870(pObject);
}
