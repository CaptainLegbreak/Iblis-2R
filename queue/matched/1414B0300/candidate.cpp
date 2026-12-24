// Reads a little-endian 16-bit value from two bytes.

// 0x00000001414B0300
unsigned short sub_00000001414B0300(const unsigned char* pBytes)
{
    return (unsigned short)((pBytes[1] << 8) | pBytes[0]);
}
