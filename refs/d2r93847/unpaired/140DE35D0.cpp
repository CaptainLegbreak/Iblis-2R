// Hands the argument to 0x14081C860 on the object 0x140924430 returns, then to 0x140E40E20 on its member at +0x38. Written from
// the disassembly.

struct sub_0000000140DE35D0_Object
{
    char _unk0x00[0x38];
    unsigned char aMember38[0x8];                    // +0x38
};

sub_0000000140DE35D0_Object* sub_0000000140924430(void* pSource);   // 0x0000000140924430
void sub_000000014081C860(void* pObject, void* pArg2);   // 0x000000014081C860
void sub_0000000140E40E20(void* pMember, void* pArg);   // 0x0000000140E40E20

// 0x0000000140DE35D0
void sub_0000000140DE35D0(void* pSource, void* pArg)
{
    sub_0000000140DE35D0_Object* pObject = sub_0000000140924430(pSource);
    sub_000000014081C860(pObject, pArg);
    sub_0000000140E40E20(pObject->aMember38, pArg);
}
