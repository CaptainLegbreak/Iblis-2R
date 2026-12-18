// Unless already done (+0x180), runs 0x140A47790 on the member at +0xD0 with the object and 0x140A74100 on it;
// returns true. Written from the disassembly.

struct sub_0000000140A4C970_Object
{
    char _unk0x000[0xD0];
    unsigned char aMemberD0[0xB0];                   // +0xD0
    bool bFlag;                                      // +0x180
};

void sub_0000000140A47790(void* pMember, sub_0000000140A4C970_Object* pObject);   // 0x0000000140A47790
bool sub_0000000140A74100(void* pObject);   // 0x0000000140A74100

// 0x0000000140A4C850
bool sub_0000000140A4C850(sub_0000000140A4C970_Object* pObject)
{
    if (!pObject->bFlag)
    {
        sub_0000000140A47790(pObject->aMemberD0, pObject);
        sub_0000000140A74100(pObject);
    }

    return true;
}
