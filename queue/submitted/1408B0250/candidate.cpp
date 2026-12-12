// Calls sub_00000001405A2EB0 with 0x400 on the member at +0x20 of the object sub_00000001405A96A0 returns.

struct sub_00000001408B0250_Object
{
    char unk0x00[0x20];
    char aMember[1];                // +0x20
};

sub_00000001408B0250_Object* sub_00000001405A96A0();   // 0x00000001405A96A0
void sub_00000001405A2EB0(void* pMember, int nValue);   // 0x00000001405A2EB0

// 0x00000001408B0250
void sub_00000001408B0250()
{
    return sub_00000001405A2EB0(sub_00000001405A96A0()->aMember, 0x400);
}
