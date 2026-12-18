// The member at +0x198 when 0x140ACB2C0 accepts the member at +0x50, else the member at +0x50. Written from the
// disassembly.

bool sub_0000000140ACB2C0(void* pMember);   // 0x0000000140ACB2C0

struct sub_0000000140AB3260_Object
{
    char _unk0x000[0x50];
    unsigned char aMember50[0x8];                    // +0x50
    char _unk0x058[0x198 - 0x58];
    unsigned char aMember198[0x8];                    // +0x198
};

// 0x0000000140AB3260
void* sub_0000000140AB3260(sub_0000000140AB3260_Object* pObject)
{
    if (!sub_0000000140ACB2C0(pObject->aMember50))
        return pObject->aMember50;
    return pObject->aMember198;
}
