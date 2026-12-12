struct D2Owner1408B0050Strc
{
    char pad0x00[0x20];
    char aMember[8];                    // 0x20
};

D2Owner1408B0050Strc* sub_00000001405AE390();   // 0x00000001405AE390
void sub_00000001405A2EB0(void* pMember, int nValue);   // 0x00000001405A2EB0

// 0x00000001408B0050
void sub_00000001408B0050()
{
    sub_00000001405A2EB0(sub_00000001405AE390()->aMember, 0x100);
}
