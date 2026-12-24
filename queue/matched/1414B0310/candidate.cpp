// Reads a little-endian 32-bit value byte by byte.
// 0x00000001414B0310
unsigned int sub_00000001414B0310(const unsigned char* pData)
{
    return ((((((unsigned int)pData[3] << 8) | pData[2]) << 8) | pData[1]) << 8) | pData[0];
}
