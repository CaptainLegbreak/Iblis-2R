// Maps pixels through a 256-entry table: the first three bytes of each 4-byte pixel go through the table, the fourth
// (alpha) is copied as is.
extern unsigned char g_0000000141E0F300[256];   // 0x0000000141E0F300

// 0x00000001410DB7C0
void sub_00000001410DB7C0(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize)
{
    unsigned char* pEnd = pDst + nSize;
    for (unsigned char* p = pDst; p < pEnd; p += 4)
    {
        const unsigned char* s = pSrc + (p - pDst);
        p[0] = g_0000000141E0F300[s[0]];
        p[1] = g_0000000141E0F300[s[1]];
        p[2] = g_0000000141E0F300[s[2]];
        p[3] = s[3];
    }
}
