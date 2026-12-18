// Forwards the byte *pValue and the byte at +0x1385DF of 0x140E21140's object to 0x140ED6950 for the member at
// +0x28. Written from the disassembly.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140ED6950(void* pMember, unsigned char nValue, unsigned char nSetting);   // 0x0000000140ED6950

// 0x00000001407BD060
void sub_00000001407BD060(unsigned char* pObject, const unsigned char* pValue)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140ED6950(pObject + 0x28, *pValue, pSettings[0x1385DF]);
}
