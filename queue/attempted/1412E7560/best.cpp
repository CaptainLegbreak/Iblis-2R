extern const int g_00000001416D4F28[6];   // 0x00000001416D4F28
extern const int g_00000001416D5028[];   // 0x00000001416D5028

// 0x00000001412E7560
int sub_00000001412E7560(int nValue, unsigned char* pOut)
{
    int nCount = 0;
    for (const int* p = g_00000001416D4F28; p < g_00000001416D4F28 + 6; ++p)
    {
        if (nValue <= *p)
            continue;
        ++nCount;
    }
    unsigned char* p = pOut + nCount;
    unsigned int n = (unsigned int)nValue;
    for (int nLeft = nCount; nLeft > 0; --nLeft)
    {
        *p-- = (unsigned char)((n & 0x3f) | 0x80);
        n >>= 6;
    }
    *p = (unsigned char)(n | ((const unsigned char*)g_00000001416D5028)[nCount * 4]);
    return nCount + 1;
}
