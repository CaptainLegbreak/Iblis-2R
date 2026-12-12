extern const unsigned char g_000000014165F680[];   // 0x000000014165F680

// 0x00000001409E4A70
int sub_00000001409E4A70(unsigned int nChar)
{
    if (nChar <= 0x7F)
        return (1 << (nChar & 7)) & g_000000014165F680[nChar >> 3];
    return 0;
}
