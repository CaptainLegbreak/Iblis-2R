// Unless the flag at +0x180 is set, runs 0x140A47790 on the member at +0xD0 with the object; always true.

struct sub_0000000140A4C970_Object
{
    char _unk0x000[0xD0];
    char tMember;                                    // +0xD0
    char _unk0x0D1[0xAF];
    bool bFlag;                                      // +0x180
};

void sub_0000000140A47790(void* pMember, sub_0000000140A4C970_Object* pObject);   // 0x0000000140A47790

// 0x0000000140A4C970
bool sub_0000000140A4C970(sub_0000000140A4C970_Object* pObject)
{
    if (!pObject->bFlag)
    {
        sub_0000000140A47790(&pObject->tMember, pObject);
    }

    return true;
}
