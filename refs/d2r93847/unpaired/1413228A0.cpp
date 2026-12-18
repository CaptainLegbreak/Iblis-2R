// Reads two 16-bit values with 0x141322720 and combines them high word first. Written from the disassembly.

int sub_0000000141322720(void* pReader);   // 0x0000000141322720

// 0x00000001413228A0
int sub_00000001413228A0(void* pReader)
{
    const int nHigh = sub_0000000141322720(pReader);
    return (nHigh << 16) + sub_0000000141322720(pReader);
}
