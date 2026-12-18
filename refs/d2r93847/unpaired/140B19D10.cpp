// Runs 0x140B16430 on the member at +0xA0 with the int at +0x78, and reports success.

struct sub_0000000140B19D10_Object
{
    char _unk0x00[0x78];
    int nField78;                                    // +0x78
    char _unk0x7C[0x24];
    char tMember;                                    // +0xA0
};

void sub_0000000140B16430(void* pMember, int nValue);   // 0x0000000140B16430

// 0x0000000140B19D10
bool sub_0000000140B19D10(sub_0000000140B19D10_Object* pObject)
{
    sub_0000000140B16430(&pObject->tMember, pObject->nField78);
    return true;
}
