// Runs 0x14121BCA0 with the byte at +0x10888 and returns the address of the member at +0x14.

struct sub_000000014121D120_Object
{
    char _unk0x00000[0x14];
    char tMember;                                    // +0x14
    char _unk0x00015[0x10873];
    unsigned char nValue;                            // +0x10888
};

void sub_000000014121BCA0(unsigned char nValue);   // 0x000000014121BCA0

// 0x000000014121D120
void* sub_000000014121D120(sub_000000014121D120_Object* pObject)
{
    sub_000000014121BCA0(pObject->nValue);
    return &pObject->tMember;
}
