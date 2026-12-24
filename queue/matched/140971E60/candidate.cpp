extern const unsigned char g_000000014157DD30[];   // 0x000000014157DD30

// 0x0000000140971E60
int sub_0000000140971E60(unsigned int nChar)
{
    if (nChar <= 0x7F)
        return (1 << (nChar & 7)) & g_000000014157DD30[nChar >> 3];
    return 0;
}
