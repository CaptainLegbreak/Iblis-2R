struct sub_0000000140AC1550Strc
{
    char pad0[0x8];
    unsigned char nFlags;
    char pad9;
    char szBuf[0xE];
    char* pStr;
};

// 0x0000000140AC1550
char* sub_0000000140AC1550(sub_0000000140AC1550Strc* p)
{
    return (p->nFlags & 2) ? p->szBuf : p->pStr;
}
