// Runs 0x141239A70 on the member at +0x20, then clears the two pointers at +0x00 and +0x08.

struct sub_00000001411BBAA0_Object
{
    void* pValue0x00;                                // +0x00
    void* pValue0x08;                                // +0x08
    char _unk0x10[0x10];
    char tMember;                                    // +0x20
};

void sub_0000000141239A70(void* pMember);   // 0x0000000141239A70

// 0x00000001411BBAA0
void sub_00000001411BBAA0(sub_00000001411BBAA0_Object* pObject)
{
    sub_0000000141239A70(&pObject->tMember);
    pObject->pValue0x00 = nullptr;
    pObject->pValue0x08 = nullptr;
}
