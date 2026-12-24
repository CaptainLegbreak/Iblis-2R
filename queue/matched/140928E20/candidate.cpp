// Calls sub_000000014081A630 on the member at +0x10 with 0.

struct sub_0000000140928E20_Object
{
    char unk0x00[0x10];
    char aMember[1];                // +0x10
};

void sub_000000014081A630(void* pMember, int nValue);   // 0x000000014081A630

// 0x0000000140928E20
void sub_0000000140928E20(sub_0000000140928E20_Object* pObject)
{
    return sub_000000014081A630(pObject->aMember, 0);
}
