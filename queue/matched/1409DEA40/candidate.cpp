extern const unsigned short g_000000014165F0E0[0x100];   // 0x000000014165F0E0

// 0x00000001409DEA40
unsigned short sub_00000001409DEA40(unsigned int nIndex)
{
    if (nIndex < 0x100)
        return g_000000014165F0E0[nIndex];
    return 0;
}
