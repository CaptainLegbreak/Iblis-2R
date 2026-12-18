// Reads two 16-bit values with 0x1413227E0 and combines them low word first. Written from the disassembly.

int sub_00000001413227E0(void* pReader);   // 0x00000001413227E0

// 0x00000001413228D0
int sub_00000001413228D0(void* pReader)
{
    const int nLow = sub_00000001413227E0(pReader);
    return (sub_00000001413227E0(pReader) << 16) + nLow;
}
