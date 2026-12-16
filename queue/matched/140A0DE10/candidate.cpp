extern const signed char g_00000001416700B0[];   // 0x00000001416700B0

struct Reader_140A0DE10
{
    char unk0x00[0x18];
    int nError;                             // 0x18
    char unk0x1C[0x208 - 0x1C];
    const unsigned char* pData;             // 0x208
    int nPos;                               // 0x210
    int nSize;                              // 0x214
    unsigned char nCode;                    // 0x218
    int nLength;                            // 0x21C
};

// 0x0000000140A0DE10
bool sub_0000000140A0DE10(Reader_140A0DE10* pReader)
{
    pReader->nPos += pReader->nLength;
    if (pReader->nPos >= pReader->nSize)
    {
        pReader->nError = 0x83;
        return true;
    }
    pReader->nCode = pReader->pData[pReader->nPos];
    pReader->nLength = g_00000001416700B0[pReader->nCode];
    if (pReader->nLength < 0)
    {
        if (pReader->nPos + 1 >= pReader->nSize)
        {
            pReader->nError = 0x83;
            return true;
        }
        pReader->nLength = 2 - pReader->pData[pReader->nPos + 1] * pReader->nLength;
    }
    if (pReader->nPos + pReader->nLength > pReader->nSize)
    {
        pReader->nError = 0x83;
        return true;
    }
    return false;
}
