// Reads a little-endian 16-bit value from two bytes.

// 0x000000014153E940
unsigned short sub_000000014153E940(const unsigned char* pBytes)
{
    return (unsigned short)((pBytes[1] << 8) | pBytes[0]);
}
