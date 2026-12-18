// When both bits 0x30000 of the flags are set, runs 0x140B49F60 with 0x1434C6D60; then 0x140A62980 on the member at
// +0x08. Written from the disassembly.

extern unsigned char g_00000001434C6D60[];   // 0x00000001434C6D60
void sub_0000000140B49F60(void* pObject, void* pArg);   // 0x0000000140B49F60
void sub_0000000140A62980(void* pMember);   // 0x0000000140A62980

struct sub_0000000140B49F20_Object
{
    unsigned int nFlags;                             // +0x00
    char _unk0x04[0x4];
    unsigned char aMember08[0x8];                    // +0x08
};

// 0x0000000140B49F20
void sub_0000000140B49F20(sub_0000000140B49F20_Object* pObject)
{
    if ((pObject->nFlags & 0x30000) == 0x30000)
        sub_0000000140B49F60(pObject, g_00000001434C6D60);
    sub_0000000140A62980(pObject->aMember08);
}
