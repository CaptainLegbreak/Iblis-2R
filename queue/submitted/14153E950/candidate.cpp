// Reads a little-endian 32-bit value byte by byte.
// 0x000000014153E950
unsigned int sub_000000014153E950(const unsigned char* pData)
{
    return ((((((unsigned int)pData[3] << 8) | pData[2]) << 8) | pData[1]) << 8) | pData[0];
}
